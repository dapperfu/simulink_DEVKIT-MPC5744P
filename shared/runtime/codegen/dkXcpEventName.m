function name = dkXcpEventName(periods, k)
% Purpose: DAQ event name of model rate k: event_10ms, event_500us, and
%   event_10ms-2, -3, ... when earlier rates have the same name.
% Rationale: One rule for the names in the generated rate table, the A2L and
%   the XCP server, so a name always tells which rate runs there.
% Assumptions: periods lists every rate in seconds, in rate table order; k is
%   1-based. A period below 1 us cannot be a runtime rate.
% Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
arguments
    periods (1,:) double {mustBePositive}
    k (1,1) double {mustBeInteger, mustBePositive}
end
stems = arrayfun(@stem, periods(1:k), 'UniformOutput', false);
name = stems{k};
n = nnz(strcmp(stems, name));
if n > 1
    name = sprintf('%s-%d', name, n);
end
end

function s = stem(period)
us = round(period * 1e6);
if mod(us, 1000) == 0
    s = sprintf('event_%dms', us / 1000);
else
    s = sprintf('event_%dus', us);
end
end
