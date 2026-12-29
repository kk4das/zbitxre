#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
#
# kk4das_build.sh — moves a radio that runs Farhan's zbitxre, an sbitx v3 or a
# zbitx, to KK4DAS's build of it, and back. Run on the radio, as its user:
#
#     curl -fsSL https://raw.githubusercontent.com/kk4das/zbitxre/kk4das-release/setup/kk4das_build.sh | bash
#
# and to go back to Farhan's:
#
#     ~/zbitxre/setup/kk4das_build.sh --back
#
# KK4DAS asked for it on 27 December 2026, so that others can use what is in
# their build while it waits to be merged. docs/kk4das-build.md is the page
# for those who do.
#
# WHAT IT DOES
#
# It looks before it changes anything: that this is an sbitx v3 or a zbitx,
# by its own hw_settings.ini, that zbitxre is there already, and that no file git keeps
# has been changed. It says what it will do and asks. Then it fetches the
# branch kk4das-release, makes the radio's copy follow it, and has
# setup/update.sh build it. The radio's UPDATE goes by the branch that is
# followed, so from then on it brings KK4DAS's updates and not Farhan's.
#
# kk4das-release is not the branch KK4DAS works on. It is moved, and only
# forward, to what has been run on their own radio.
#
# If the build fails or is stopped, the copy is put back on the branch it was
# on, and update.sh leaves the programs that were there.
#
# data/ is the radio's own and git does not touch it. The settings and the
# calibration are copied to data/before_kk4das all the same, the first time.
#
# The radio is not stopped or started here. It uses what was built when it is
# next started.
#
# It is all in functions, and the last line runs it: it comes down a pipe, or
# is a file that git takes away as it goes back to main, and bash has to have
# read the whole of it first.
#
# A zbitx was refused until KK4DAS asked, the same day, for one to be able to
# try it. It is told that it is among the first, and that what is new is in the
# window and not on its front panel.
#
# KK4DAS_REPO names another place to fetch from, for trying this.

REPO=${KK4DAS_REPO:-https://github.com/kk4das/zbitxre.git}
REMOTE=kk4das
BRANCH=kk4das-release
HERE=$HOME/zbitxre
KEPT=data/before_kk4das
PAGE=https://github.com/kk4das/zbitxre/blob/kk4das-release/docs/kk4das-build.md

say() { echo "kk4das: $*"; }
stop() { say "$*"; say "nothing was changed."; exit 1; }

# the script itself may come down the pipe, so the answer is read from the
# terminal. The question is put to the terminal by itself: bash gives read's
# own to stderr, which is shut here to hide the fault when there is no
# terminal. Until 29 December 2026 the question was hidden with it, and the
# script seemed to hang
is_agreed() {
	local answer
	{ printf 'kk4das: %s [y/N] ' "$1" > /dev/tty && read -r answer < /dev/tty; } 2> /dev/null || return 1
	case "$answer" in [yY]*) return 0 ;; *) return 1 ;; esac
}

look_first() {
	[ "$(id -u)" -ne 0 ] || stop "run this as the radio's user, not as root."
	[ -d "$HERE/.git" ] \
		|| stop "there is no zbitxre in $HERE. Install Farhan's first, from https://my.sbitx.net/upgrade, and run this again."
	cd "$HERE" || exit 1
	[ -z "$(git status --porcelain --untracked-files=no)" ] \
		|| stop "files in $HERE have been changed; 'git status' there says which."
}

# builds the branch that has just been gone to, or goes back to the one
# before. Ctrl-C reaches update.sh too, which puts the programs back; this
# has to outlive it to put the branch back
build_or_return_to() {
	trap : INT
	if ! setup/update.sh < /dev/null; then
		git checkout --quiet "$1"
		say "it was not built. The radio is as it was, on $1."
		exit 1
	fi
	trap - INT
}

go_to_kk4das() {
	local radio was url
	radio=$(sed -n 's/^radio *= *//p' data/hw_settings.ini 2> /dev/null | head -1 | tr -d ' \r')
	# a zbitx's older file has its number and not its name
	[ -z "$radio" ] && grep -q '^hw *= *4' data/hw_settings.ini 2> /dev/null && radio=zbitx
	case "$radio" in
	sbitxv3|zbitx) ;;
	*) stop "this build is for the sbitx v3 and the zbitx, and this radio is '${radio:-not named}' in data/hw_settings.ini." ;;
	esac
	was=$(git symbolic-ref --quiet --short HEAD) || stop "$HERE is on no branch; 'git status' there says more."
	url=$(git remote get-url "$REMOTE" 2> /dev/null)
	[ -z "$url" ] || [ "$url" = "$REPO" ] || stop "there is another remote named $REMOTE here, $url."

	say "this moves the radio from '$was' to KK4DAS's build of zbitxre."
	say "it is not Farhan's release: tell KK4DAS of any trouble with it, not Farhan."
	say "your settings, calibration and logbook stay. To go back: ~/zbitxre/setup/kk4das_build.sh --back"
	if [ "$radio" = zbitx ]; then
		say "it has been used on an sbitx v3, and is only now being tried on a zbitx."
		say "what is new is in the window, on a monitor or a remote desktop, and not on the front panel."
	fi
	if grep -q '^\[tcxo\]' data/hw_settings.ini; then
		say "this build uses the [tcxo] cal in your hw_settings.ini. Your frequency may move a little: check it against WWV."
	fi
	is_agreed "Go on?" || stop "as you wish."

	git fetch --quiet "$REPO" "+refs/heads/$BRANCH:refs/remotes/$REMOTE/$BRANCH" \
		|| stop "$REPO could not be reached."
	[ -n "$url" ] || git remote add -t "$BRANCH" "$REMOTE" "$REPO"
	if git show-ref --verify --quiet "refs/heads/$BRANCH"; then
		git checkout --quiet "$BRANCH" || stop "git could not go to $BRANCH."
		git branch --quiet --set-upstream-to="$REMOTE/$BRANCH"
	else
		git checkout --quiet -b "$BRANCH" --track "$REMOTE/$BRANCH" || stop "git could not go to $BRANCH."
	fi
	if [ ! -d "$KEPT" ]; then
		mkdir -p "$KEPT"
		cp -p data/hw_settings.ini data/user_settings.ini "$KEPT/" 2> /dev/null
	fi
	build_or_return_to "$was"
	[ -f data/cty.dat ] || setup/fetch_countries.sh \
		|| say "the DX tab goes without regions until setup/fetch_countries.sh is run."
	say "done. When the radio is receiving, close it and start it again."
	say "from now on SET, UPDATE brings KK4DAS's updates. $PAGE"
}

go_back() {
	local was
	was=$(git symbolic-ref --quiet --short HEAD) || stop "$HERE is on no branch; 'git status' there says more."
	[ "$was" != main ] || stop "the radio is on Farhan's main already."
	is_agreed "Go back from '$was' to Farhan's main?" || stop "as you wish."
	git checkout --quiet main || stop "git could not go to main."
	build_or_return_to "$was"
	say "done. When the radio is receiving, close it and start it again."
	say "from now on SET, UPDATE brings Farhan's updates."
}

main() {
	case "$1" in
	"") look_first; go_to_kk4das ;;
	--back) look_first; go_back ;;
	*) echo "usage: kk4das_build.sh [--back]"; exit 2 ;;
	esac
}

main "$@"; exit
