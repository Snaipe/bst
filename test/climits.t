#!/usr/bin/env cram.sh

We can fill the array with both limit options

	$ i=0; set --; while [ "$i" -lt 4096 ]; do
	> if [ $((i % 2)) -eq 0 ]; then set -- "$@" --limit x=1;
	> else set -- "$@" --try-limit x=1; fi;
	> i=$((i + 1)); done; bst "$@" --help >/dev/null

We reject the next limit instead of writing past the array

	$ i=0; set --; while [ "$i" -lt 4096 ]; do
	> if [ $((i % 2)) -eq 0 ]; then set -- "$@" --limit x=1;
	> else set -- "$@" --try-limit x=1; fi;
	> i=$((i + 1)); done; bst "$@" --limit x=1 --help >/dev/null
	bst: can only set a maximum of 4096 limits
	[1]
