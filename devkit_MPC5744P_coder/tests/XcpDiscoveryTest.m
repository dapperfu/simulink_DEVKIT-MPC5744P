classdef XcpDiscoveryTest < matlab.unittest.TestCase
    % Purpose: Check XCP selection, identifiers and the manifest on a small model.
    % Rationale: Discovery and identifiers need only Simulink; A2L against the
    %   ELF and the target XCP server wait for XCP-000 and stay PENDING.
    % Reference: Req: XCP-001, XCP-002, XCP-003, XCP-004, XCP-004-1, XCP-004-2, XCP-009, plans/20261222_125823_path-b-system-object-target.md

    properties
        Model = 'dk_xcpm'
    end

    methods (TestClassSetup)
        function addPaths(tc)
            root = fileparts(fileparts(mfilename('fullpath')));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(root));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(fullfile(fileparts(root), 'shared', 'xcp')));
            tc.applyFixture(matlab.unittest.fixtures.WorkingFolderFixture);
        end
    end

    methods (TestMethodSetup)
        function buildModel(tc)
            m = tc.Model;
            new_system(m);
            tc.addTeardown(@() close_system(m, 0));
            set_param(m, 'Solver', 'FixedStepDiscrete', 'FixedStep', '0.01');
            ws = get_param(m, 'ModelWorkspace');
            assignin(ws, 'Kp', Simulink.Parameter(single(2)));
            assignin(ws, 'plainGain', 3);
            add_block('simulink/Sources/Constant', [m '/C'], 'Value', 'single(1)');
            add_block('simulink/Math Operations/Gain', [m '/G1'], 'Gain', 'Kp');
            add_block('simulink/Math Operations/Gain', [m '/G2'], 'Gain', 'Kp');
            add_block('simulink/Math Operations/Gain', [m '/G3'], 'Gain', 'plainGain');
            add_block('simulink/Sinks/Terminator', [m '/T1']);
            add_block('simulink/Sinks/Terminator', [m '/T2']);
            add_block('simulink/Sinks/Terminator', [m '/T3']);
            add_line(m, 'C/1', 'G1/1');
            add_line(m, 'C/1', 'G2/1');
            add_line(m, 'C/1', 'G3/1');
            add_line(m, 'G1/1', 'T1/1');
            add_line(m, 'G2/1', 'T2/1');
            add_line(m, 'G3/1', 'T3/1');
            ph = get_param([m '/G1'], 'PortHandles');
            set_param(ph.Outport(1), 'TestPoint', 'on', 'Name', 'scaled');
            ph = get_param([m '/G2'], 'PortHandles');
            set_param(ph.Outport(1), 'TestPoint', 'on');
        end
    end

    methods (Test)
        function selectsOnlyMarkedObjects(tc)
            inv = devkit_MPC5744P_coder.xcp.discover(tc.Model);
            tc.verifyEqual(sort({inv.kind}), {'calibration', 'measurement', 'measurement'});
            cal = inv(strcmp({inv.kind}, 'calibration'));
            tc.verifyEqual(cal.id, 'dk_xcpm_Kp');
            tc.verifyEqual(cal.access, 'read-write');
            tc.verifyNumElements(cal.users, 2, 'one writable value for both uses');
            tc.verifyTrue(any(strcmp({inv.id}, 'dk_xcpm_scaled')));
            tc.verifyTrue(all(cellfun(@(s) ~isempty(regexp(s, '^[A-Za-z_]\w*$', 'once')), {inv.id})));
        end

        function unnamedSignalUsesBlockIdentity(tc)
            inv = devkit_MPC5744P_coder.xcp.discover(tc.Model);
            sid = strrep(Simulink.ID.getSID([tc.Model '/G2']), ':', '_');
            tc.verifyTrue(any(strcmp({inv.id}, ['dk_xcpm_' sid '_out1'])));
        end

        function collidingLabelsStayUnique(tc)
            ph = get_param([tc.Model '/G2'], 'PortHandles');
            set_param(ph.Outport(1), 'Name', 'scaled');
            inv = devkit_MPC5744P_coder.xcp.discover(tc.Model);
            tc.verifyEqual(numel(unique({inv.id})), numel(inv));
        end

        function longNamesGetDeterministicHash(tc)
            a = dk_xcp.identifier({'m', repmat('x', 1, 40)}, 32);
            b = dk_xcp.identifier({'m', repmat('x', 1, 40)}, 32);
            c = dk_xcp.identifier({'m', [repmat('x', 1, 39) 'y']}, 32);
            tc.verifyEqual(numel(a), 32);
            tc.verifyEqual(a, b);
            tc.verifyNotEqual(a, c);
            tc.verifyEqual(dk_xcp.identifier({'1bad name'}), '_1bad_name');
        end

        function manifestListsEveryObject(tc)
            m = devkit_MPC5744P_coder.xcp.manifest(tc.Model, fullfile(pwd, 'xcp.json'));
            j = jsondecode(fileread('xcp.json'));
            tc.verifyEqual(j.schema, 'devkit-xcp-manifest');
            tc.verifyNumElements(m.objects, 3);
            cal = m.objects(strcmp({m.objects.kind}, 'calibration'));
            tc.verifyEqual(cal.type, 'single');
            tc.verifyEqual(cal.address, 'PENDING');
        end
    end
end
