classdef tSilPair < matlab.unittest.TestCase
    % Purpose: Prove the SIL pair harness on the existing HelloWorld ELFs before any vendor remake
    %   relies on it.
    % Rationale: A harness that passes everything is worthless, so it must both pass a pair that
    %   behaves the same (the vendor Heartbeat against itself: QEMU -icount lockstep is
    %   deterministic) and fail a pair that does not (vendor Heartbeat against HelloWorld_coder,
    %   which blinks the LEDs at other rates and sends other CAN frames), naming what differs.
    %   Heartbeat, not Hello_World: the vendor Hello_World ELF stalls at 0x00000060 under the
    %   installed QEMU (powerpc-vle-qemu 7dc6247bc1), which sil_diff rejects as not comparable.
    % Assumptions: The vendor repository, QEMU, its source tree and vcan0 are present; otherwise
    %   the tests are filtered, not failed.
    % Constraints: 1.2 s runs: long enough for HelloWorld_coder's red LED (0.5 s period) to toggle
    %   twice and for Heartbeat's CAN frames and LED pattern to show.
    % Reference: plans/20261223_025308_vendor-example-coder-remakes.md

    properties (Constant)
        Vendor = '/projects/DEVKIT-MPC5744P-Examples/examples/basics/Heartbeat/Heartbeat.elf'
        Model = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), ...
            'examples', 'HelloWorld_coder', 'HelloWorld_coder.elf')
    end

    methods (TestClassSetup)
        function toolsPresent(tc)
            tc.assumeTrue(isfile(tc.Vendor), 'vendor Heartbeat.elf not built');
            tc.assumeTrue(isfile(tc.Model), 'HelloWorld_coder.elf not built');
            [s, ~] = system('ip link show vcan0');
            tc.assumeEqual(s, 0, 'SocketCAN vcan0 is not up');
        end
    end

    methods (Test)
        function samePairPasses(tc)
            v = silPair(tc.Vendor, tc.Vendor, 'Ms', 1200);
            tc.verifyTrue(v.pass, strjoin(string(v.mismatches), newline));
            tc.verifyEqual(v.status, 0);
            tc.verifyNotEmpty(v.nets, 'the run recorded no nets, so nothing was compared');
        end

        function differentPairFailsAndSaysWhy(tc)
            v = silPair(tc.Vendor, tc.Model, 'Ms', 1200);
            tc.verifyFalse(v.pass);
            tc.verifyEqual(v.status, 1);
            tc.verifyNotEmpty(v.mismatches);
            tc.verifyTrue(any(contains(string(v.mismatches), "CAN")), 'the CAN difference is named');
        end
    end
end
