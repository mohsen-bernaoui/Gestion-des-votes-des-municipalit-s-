#!/bin/bash
# Clicks through the real program on a virtual screen, checks the file it writes,
# and saves screenshots into docs/.
#   docker build -t votes-shot tests
#   docker run --rm -v "$PWD:/src" votes-shot bash /src/tests/screens.sh
set -e
cp -r /src /tmp/app && cd /tmp/app && rm -f votes && make -s votes 2>/dev/null
printf '%s\n' "BV001 Nabeul Esprit M000 320 2" "BV002 Tunis Tekup M001 280 1" "BV003 Sousse Sesame M102 410 3" > bureau.txt
export DISPLAY=:99
Xvfb :99 -screen 0 1024x768x24 >/dev/null 2>&1 & sleep 1
openbox >/dev/null 2>&1 & sleep 1
./votes >/dev/null 2>&1 & sleep 2

active() { xdotool getactivewindow; }
shot() {
    sleep 1
    local id frame
    id=$(active)
    frame=$(xwininfo -frame -id "$id" | awk '/Absolute upper-left X/{x=$4}/Absolute upper-left Y/{y=$4}/Width/{w=$2}/Height/{h=$2}END{print w"x"h"+"x"+"y}')
    import -window root -crop "$frame" +repage "/src/docs/$1.png"
}
# click inside the active window
click() { xdotool mousemove --window "$(active)" "$1" "$2"; sleep 0.2; xdotool click 1; sleep 1; }
type_in() { click "$1" "$2"; xdotool key ctrl+a; xdotool type --delay 30 "$3"; sleep 0.3; }
pick() { click "$1" "$2"; for ((i = 0; i < $3; i++)); do xdotool key Down; sleep 0.15; done; xdotool key Return; sleep 0.5; }
expect() { grep -q "$1" bureau.txt || { echo "FAIL: expected '$1' in bureau.txt"; cat bureau.txt; exit 1; }; }

shot menu
click 284 298                 # list
shot list
click 156 534                 # add
type_in 380 121 BV004
pick 256 167 1
pick 256 223 1
pick 248 287 1
type_in 408 337 350
type_in 404 393 2
shot add
click 456 524                 # submit
expect "^BV004 .* 350 2$"
echo "add: ok"

click 156 534                 # add the same id again
type_in 380 121 BV004
pick 256 167 1; pick 256 223 1; pick 248 287 1
type_in 408 337 100
type_in 404 393 1
click 456 524
shot duplicate
xdotool key Return; sleep 1
[ "$(grep -c '^BV004 ' bureau.txt)" = 1 ] || { echo "FAIL: duplicate stored"; exit 1; }
echo "duplicate refused: ok"
click 41 22                   # back to the menu
click 284 298                 # list

type_in 224 373 BV004
click 472 536                 # delete
shot delete
click_yes() { xdotool key alt+y; sleep 1; }
click_yes
if grep -q '^BV004 ' bureau.txt; then echo "FAIL: not deleted"; exit 1; fi
echo "delete: ok"

type_in 224 373 Tunis
click 472 448                 # search
shot search

type_in 224 373 BV001
click 152 448                 # edit
shot edit
type_in 400 317 500
click 252 482                 # save
expect "^BV001 .* 500 2$"
echo "edit: ok"
cat bureau.txt
