function blkStruct = slblocks
% Purpose: Register the Path A library as its own Simulink Library Browser entry.
% Rationale: Each target owns a separate browser entry so selecting a library selects the path.
% Reference: Req: LIB-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
Browser.Library = 'devkit_MPC5744P_tlc';
Browser.Name = 'DEVKIT-MPC5744P (S-Function and TLC)';
blkStruct.Browser = Browser;
end
