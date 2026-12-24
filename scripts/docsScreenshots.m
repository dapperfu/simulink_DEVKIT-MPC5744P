function docsScreenshots(outDir)
%DOCSSCREENSHOTS Render library, HelloWorld2 and block dialog images for docs/.
%   docsScreenshots() writes PNGs to docs/images. Runs without a desktop:
%   diagrams use print -s; block dialogs are drawn from each mask's
%   Simulink.Mask parameters (prompt, type, current value, options).
if nargin < 1
    outDir = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'docs', 'images');
end
if ~exist(outDir, 'dir'), mkdir(outDir); end
res = '-r110';

for lib = {'devkit_MPC5744P_coder', 'devkit_MPC5744P_tlc'}
    load_system(lib{1});
    print(['-s' lib{1}], '-dpng', res, fullfile(outDir, ['library_' erase(lib{1}, 'devkit_MPC5744P_') '.png']));
end

mdl = 'HelloWorld2_coder';
load_system(mdl);
print(['-s' mdl], '-dpng', res, fullfile(outDir, 'helloworld2_top.png'));
subs = find_system(mdl, 'SearchDepth', 1, 'BlockType', 'SubSystem');
% Config blocks are masked placeholders with nothing inside to draw.
subs = subs(~startsWith(get_param(subs, 'MaskType'), 'DK-'));
for i = 1:numel(subs)
    name = lower(get_param(subs{i}, 'Name'));
    print(['-s' subs{i}], '-dpng', res, fullfile(outDir, ['helloworld2_' name '.png']));
end

dialogBlocks = {'FlexCAN Config', 'FlexCAN Transmit', 'FlexCAN Receive', ...
    'ADC Config', 'UART Config', 'SIUL2 Digital Output', 'XCP Server on CAN'};
for i = 1:numel(dialogBlocks)
    blk = ['devkit_MPC5744P_coder/' dialogBlocks{i}];
    file = fullfile(outDir, ['dialog_' lower(regexprep(dialogBlocks{i}, '\W+', '_')) '.png']);
    drawMaskDialog(blk, file);
end
end

function drawMaskDialog(blk, file)
% Draw a block-parameters style dialog from the mask's parameter list.
m = Simulink.Mask.get(blk);
params = m.Parameters;
params = params(arrayfun(@(p) strcmp(p.Visible, 'on'), params));
rowH = 30; w = 560; top = 110;
h = top + rowH * numel(params) + 60;
fig = figure('Visible', 'off', 'Color', [0.94 0.94 0.94], 'Units', 'pixels', ...
    'Position', [0 0 w h]);
ax = axes(fig, 'Units', 'pixels', 'Position', [0 0 w h], 'XLim', [0 w], 'YLim', [0 h], ...
    'YDir', 'reverse', 'Visible', 'off');
hold(ax, 'on');
txt = @(x, y, s, varargin) text(ax, x, y, s, 'Interpreter', 'none', 'FontName', 'Helvetica', ...
    'FontSize', 9, 'VerticalAlignment', 'middle', varargin{:});

rectangle(ax, 'Position', [0 0 w 26], 'FaceColor', [0.85 0.88 0.93], 'EdgeColor', 'none');
txt(10, 13, ['Block Parameters: ' get_param(blk, 'Name')], 'FontWeight', 'bold');
txt(10, 42, m.Type, 'FontWeight', 'bold');
% Wrap long descriptions by hand: text in axes does not wrap.
lines = wrapText(m.Description, 95);
for k = 1:min(numel(lines), 3)
    txt(10, 56 + (k - 1) * 13, lines{k}, 'FontSize', 8, 'Color', [0.25 0.25 0.25]);
end

labelW = 250;
for i = 1:numel(params)
    p = params(i);
    y = top + (i - 1) * rowH;
    switch p.Type
        case 'checkbox'
            rectangle(ax, 'Position', [12 y - 6 12 12], 'FaceColor', 'w', 'EdgeColor', [0.4 0.4 0.4]);
            if strcmp(p.Value, 'on'), txt(13, y, char(10003), 'FontWeight', 'bold'); end
            txt(32, y, p.Prompt);
        otherwise
            txt(12, y, p.Prompt);
            rectangle(ax, 'Position', [labelW y - 10 w - labelW - 14 20], 'FaceColor', 'w', ...
                'EdgeColor', [0.6 0.6 0.6]);
            txt(labelW + 6, y, p.Value);
            if strcmp(p.Type, 'popup')
                txt(w - 28, y, char(9662), 'FontSize', 10);
            end
    end
end
by = h - 30;
labels = {'OK', 'Cancel', 'Help', 'Apply'};
for k = 1:numel(labels)
    x = w - (numel(labels) - k + 1) * 76;
    rectangle(ax, 'Position', [x by - 11 68 22], 'FaceColor', [0.98 0.98 0.98], ...
        'EdgeColor', [0.55 0.55 0.55], 'Curvature', 0.2);
    txt(x + 34, by, labels{k}, 'HorizontalAlignment', 'center');
end
exportgraphics(fig, file, 'Resolution', 110);
close(fig);
end

function lines = wrapText(s, n)
words = strsplit(s, ' ');
lines = {''};
for k = 1:numel(words)
    if strlength(lines{end}) + strlength(words{k}) + 1 > n
        lines{end + 1} = words{k}; %#ok<AGROW>
    else
        lines{end} = strtrim([lines{end} ' ' words{k}]);
    end
end
end
