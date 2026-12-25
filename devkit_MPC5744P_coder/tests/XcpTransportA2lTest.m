classdef XcpTransportA2lTest < matlab.unittest.TestCase
    % Purpose: AT-10. Build HelloWorld2_coder and check that the A2L carries XCP_ON_CAN with the XCP
    %   Server on CAN block's identifiers and the FlexCAN Config bit rate, and a PROTOCOL_LAYER,
    %   read by xcp-a2l from the ELF; then again with 29-bit identifiers (bit 31 set).
    % Rationale: The expected values come from the blocks (dkXcpTransportEmit, dkConfigEmit), and
    %   the A2L from the build, so the test spans model -> record -> ELF -> A2L.
    % Assumptions: The installed xcp-a2l reads dk_xcp_transport_cfg (xcp-tools-rs 1161dbe or
    %   later); an older one writes no XCP_ON_CAN and the test fails. A target build takes minutes.
    % Constraints: Works on a copy of the example in a temporary folder, so the example's build
    %   artifacts stay untouched.
    % Reference: Req: XCP-014, XCP-014-1, XCP-014-2, plans/20261224_112643_a2l-transport-from-elf.md

    properties
        Model = 'HelloWorld2_coder'
    end

    properties (TestParameter)
        idFormat = {'Standard (11-bit)', 'Extended (29-bit)'}
    end

    methods (TestClassSetup)
        function copyExample(tc)
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            example = fullfile(root, 'examples', 'HelloWorld2_coder');
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(root));
            devkit_MPC5744P_init('coder');
            tc.addTeardown(@() devkit_MPC5744P_cleanup('coder'));
            tc.applyFixture(matlab.unittest.fixtures.WorkingFolderFixture);
            copyfile(fullfile(example, 'HelloWorld2_coder.slx'), pwd);
            copyfile(fullfile(example, 'HelloWorld2_init.m'), pwd);
        end
    end

    methods (Test)
        function a2lCarriesBlockTransport(tc, idFormat)
            m = tc.Model;
            load_system(m);
            tc.addTeardown(@() close_system(m, 0));
            can = find_system(m, 'LookUnderMasks', 'all', 'FollowLinks', 'on', 'Tag', 'DK-0027');
            tc.assertNumElements(can, 1);
            extended = strcmp(idFormat, 'Extended (29-bit)');
            if extended
                set_param(can{1}, 'extended', idFormat, 'cro_id', '419037425', 'dto_id', '419099904');
            end
            entry = dkXcpTransportEmit(m);
            entry = entry(strcmp({entry.kind}, 'CAN'));
            cfg = dkConfigEmit(m);
            canCfg = cfg(strcmp({cfg.cname}, 'CAN') & [cfg.instance] == entry.instance);
            tc.assertNumElements(canCfg, 1);

            slbuild(m);
            a2l = fileread(fullfile(pwd, [m '.a2l']));

            flag = 0;
            if extended
                flag = 2^31;
            end
            expected = sprintf('CAN_ID_MASTER 0x%X CAN_ID_SLAVE 0x%X BAUDRATE %u', ...
                entry.cro_id + flag, entry.dto_id + flag, canCfg.values.bitrate);
            tc.verifySubstring(a2l, expected);
            tc.verifyTrue(contains(a2l, '/begin PROTOCOL_LAYER 0x0100 '), ...
                'The A2L has no PROTOCOL_LAYER.');
        end
    end
end
