#!/usr/bin/env fish

set dir "."
if not test -f "$dir/makefile"
    set dir ".."
end
cd "$dir"

set out "$(make 2>&1)"
or begin
    echo $out
    exit 0
end

if test "$argv[1]" = run
    set out "$(./build/game 2>&1)"
    or echo $out
end
