function styleBlocks(handles)
%STYLEBLOCKS Apply house style to blocks before layout.
%   styleBlocks(HANDLES) changes only block appearance, never behavior:
%     Constant and Gain  widened, and heightened to at least 30, so the
%                        value or variable name shows in full.
%     Sum, 2 inputs      round with a leading bar: '|++' or '|+-'.
%     Sum, 4+ inputs     rectangular.
%     SubSystem          (MATLAB Function included) widened so the input
%                        port labels, the icon text and the output port
%                        labels sit side by side without overlap, and
%                        heightened to 50 per port on the busier side.
%     MATLABSystem       sized from the System object's layoutText:
%                        icon centred between equal label margins, tall
%                        enough for every icon line; may shrink.
%   Each block keeps its left edge and vertical centre.
%
%   Example:
%     h = get_param(find_system(gcs, 'SearchDepth', 1, 'Type', 'Block'), 'Handle');
%     styleBlocks([h{:}]);

for k = 1:numel(handles)
    h = handles(k);
    switch get_param(h, 'BlockType')
        case 'Constant'
            fitText(h, get_param(h, 'Value'));
        case 'Gain'
            fitText(h, get_param(h, 'Gain'));
        case 'Sum'
            styleSum(h);
        case 'SubSystem'
            fitPorts(h);
        case 'MATLABSystem'
            fitSystem(h);
    end
end
end

function fitText(h, text)
%FITTEXT Size a block so TEXT fits on its icon.
% Average glyph width is about 0.65 of the font size in the default font.
fontSize = get_param(h, 'FontSize');
if fontSize <= 0
    fontSize = 10;
end
width = max(30, ceil(0.65 * fontSize * strlength(text)) + 20);
height = 30;
p = get_param(h, 'Position');
centre = (p(2) + p(4)) / 2;
width = max(width, p(3) - p(1));
height = max(height, p(4) - p(2));
set_param(h, 'Position', round([p(1), centre - height / 2, ...
    p(1) + width, centre + height / 2]));
end

function styleSum(h)
%STYLESUM Round '|' form for 2 inputs, rectangular for more than 3.
signs = erase(get_param(h, 'Inputs'), '|');
count = str2double(signs);
if ~isnan(count)
    signs = repmat('+', 1, count);
end
if strlength(signs) == 2
    set_param(h, 'IconShape', 'round', 'Inputs', ['|' char(signs)]);
elseif strlength(signs) > 3
    set_param(h, 'IconShape', 'rectangular', 'Inputs', char(signs));
end
end

function fitPorts(h)
%FITPORTS Size a subsystem so port labels and icon text do not overlap.
% Labels are the names of the Inport and Outport blocks inside. The icon
% text is the function name of a MATLAB Function block, else none.
sys = getfullname(h);
ins = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', ...
    'FollowLinks', 'on', 'BlockType', 'Inport');
outs = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', ...
    'FollowLinks', 'on', 'BlockType', 'Outport');
inText = longest(blockNames(ins));
outText = longest(blockNames(outs));
iconText = 0;
iconExtra = 0;
if strcmp(get_param(h, 'SFBlockType'), 'MATLAB Function')
    chart = find(sfroot, '-isa', 'Stateflow.EMChart', 'Path', sys);
    if ~isempty(chart)
        tok = regexp(chart.Script, ...
            'function\s+(?:\[?[\w,\s]*\]?\s*=\s*)?(\w+)', 'tokens', 'once');
        if ~isempty(tok)
            iconText = strlength(tok{1});
        end
    end
    iconExtra = 20;
end
fitBox(h, inText, outText, iconText, iconExtra, 1, ...
    max(numel(ins), numel(outs)), false);
end

function fitSystem(h)
%FITSYSTEM Size a System object block from its layoutText.
% The object is built with the block's dialog values so the icon shows
% what the block will. Classes without layoutText keep their size.
try
    obj = feval(get_param(h, 'System'));
catch
    return
end
if ~ismethod(obj, 'layoutText')
    return
end
names = fieldnames(get_param(h, 'DialogParameters'));
for k = 1:numel(names)
    % Evaluate first: a numeric property would accept the raw text as
    % character codes. Text that does not evaluate is a dropdown label.
    value = get_param(h, names{k});
    try
        obj.(names{k}) = slResolve(value, h);
    catch
        try
            obj.(names{k}) = value;
        catch
        end
    end
end
t = obj.layoutText();
side = max(longest(t.inputs), longest(t.outputs));
fitBox(h, side, side, longest(t.icon), 0, numel(t.icon), ...
    max(numel(t.inputs), numel(t.outputs)), true);
end

function fitBox(h, inText, outText, iconText, iconExtra, iconLines, nPorts, exact)
%FITBOX Size a block so labels and icon text sit side by side.
%   Widths are in characters. Height is 50 per port, and at least the
%   icon lines at 1.4 line spacing plus a margin. With EXACT false the
%   block only grows; with EXACT true it takes the computed size.
fontSize = get_param(h, 'FontSize');
if fontSize <= 0
    fontSize = 10;
end
glyph = 0.65 * fontSize;
width = ceil(glyph * (inText + outText + iconText)) + iconExtra + 50;
height = max(50 * max(nPorts, 1), ceil(1.4 * fontSize * iconLines) + 20);
p = get_param(h, 'Position');
centre = (p(2) + p(4)) / 2;
if ~exact
    width = max(width, p(3) - p(1));
    height = max(height, p(4) - p(2));
end
set_param(h, 'Position', round([p(1), centre - height / 2, ...
    p(1) + width, centre + height / 2]));
end

function n = longest(names)
%LONGEST Length of the longest name, 0 for none.
names = string(names);
if isempty(names)
    n = 0;
else
    n = max(strlength(names));
end
end

function names = blockNames(blocks)
%BLOCKNAMES Names of BLOCKS, empty for none.
names = strings(1, 0);
for k = 1:numel(blocks)
    names(k) = get_param(blocks{k}, 'Name');
end
end
