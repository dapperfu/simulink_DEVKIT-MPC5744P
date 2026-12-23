classdef BlockInterfaceTest < matlab.unittest.TestCase
    % Purpose: Check every Path B class against the shared block interface
    %   description: ports, types, sizes, parameter defaults and ranges.
    % Reference: Req: DP-004, DP-004-1, VT-02, plans/20261222_125823_path-b-system-object-target.md

    properties (TestParameter)
        blockId = devkit_MPC5744P_coder_test_ids()
        plannedId = devkit_MPC5744P_coder_test_ids('planned')
    end

    methods (TestClassSetup)
        function addPaths(tc)
            root = fileparts(fileparts(mfilename('fullpath')));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(root));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(fullfile(root, 'tools')));
        end
    end

    methods (Test)
        function plannedPortsAndParamsMatch(tc, plannedId)
            % Planned blocks are paired by interface only (not in the library).
            tc.portsAndParamsMatch(plannedId);
        end

        function portsAndParamsMatch(tc, blockId)
            b = devkit_MPC5744P_coder_test_ifc(blockId);
            classes = devkit_MPC5744P_coder.blockClasses();
            obj = feval(classes(blockId));
            tc.verifyEqual(getNumInputs(obj), numel(b.inputs), 'input count');
            tc.verifyEqual(getNumOutputs(obj), numel(b.outputs), 'output count');
            params = b.params;
            if isempty(params)
                params = {};
            elseif ~iscell(params)
                params = num2cell(params);
            end
            for k = 1:numel(params)
                p = params{k};
                tc.verifyTrue(isprop(obj, p.name), ['missing property ' p.name]);
                if strcmp(p.type, 'string')
                    % String parameters (XCP station ID) keep their text.
                    tc.verifyEqual(obj.(p.name), p.default, ['default of ' p.name]);
                else
                    tc.verifyEqual(devkit_MPC5744P_coder.DriverBlock.paramValue(class(obj), p.name, obj.(p.name)), double(p.default), ['default of ' p.name]);
                end
            end
            mc = metaclass(obj);
            pub = mc.PropertyList(strcmp({mc.PropertyList.SetAccess}, 'public') & ~[mc.PropertyList.Hidden] & ~[mc.PropertyList.Constant]);
            % Every block also has the common sample_time parameter.
            tc.verifyEqual(sort({pub.Name}), sort([cellfun(@(p) p.name, params, 'UniformOutput', false)', {'sample_time'}]), ...
                'class exposes exactly the declared parameters');
        end

        function libraryPortsMatch(tc, blockId)
            b = devkit_MPC5744P_coder_test_ifc(blockId);
            lib = 'devkit_MPC5744P_coder';
            load_system(lib);
            idmap = jsondecode(fileread(fullfile(devkit_MPC5744P_coder.DriverBlock.sharedRoot(), 'blocks', 'block_id_map.json')));
            path = idmap.blocks(strcmp({idmap.blocks.id}, blockId)).coder;
            ph = get_param(path, 'PortHandles');
            tc.verifyNumElements(ph.Inport, numel(b.inputs));
            tc.verifyNumElements(ph.Outport, numel(b.outputs));
            tc.verifyEqual(get_param(path, 'Tag'), blockId);
        end
    end
end
