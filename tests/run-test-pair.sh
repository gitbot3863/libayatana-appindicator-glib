#!/bin/bash

export DISPLAY=""

lDisplays=(101 102 103 104 105 106 107 197 199 211 223 227 293 307 308 309 310 311 491 492 493 494 495 496 497 498 499 500 501 502 503 504 505 506 507 508 509 991 992 993 994 995 996 997 998 999 1000 1001 1002 1003 1004 1005 1006 1007 1008 1009 4703 4721 4723 4729 4733 4751 9973 9974 9975 9976 9977 9978 9979 9980 9981 9982 9983 9984 9985 9986 9987 9988 9989 9990 9991 9992 9993 9994 9995 9996 9997 9998 9999)

for nDisplay in "${lDisplays[@]}"; do
    if [ ! -e "/tmp/.X${nDisplay}-lock" ] && [ ! -S "/tmp/.X11-unix/X${nDisplay}" ]; then
        break
    fi
done

if [ "$nDisplay" = "${lDisplays[-1]}" ] && [ -e "/tmp/.X${nDisplay}-lock" ]; then
    echo "Failed to find an available X display."
    exit 1
fi

Xvfb -ac -noreset -screen 0 800x600x16 ":$nDisplay" -nolisten tcp -auth /dev/null >/dev/null 2>&1 &
pXvfb=$!

cleanup ()
{
    if [ -n "$pXvfb" ]; then
        kill "$pXvfb" 2>/dev/null
        wait "$pXvfb" 2>/dev/null
    fi
}

trap cleanup EXIT
trap 'exit 1' HUP INT QUIT TERM

nTimeout=$((SECONDS + 5))

while [ ! -S "/tmp/.X11-unix/X${nDisplay}" ]; do
    if ! kill -0 "$pXvfb" 2>/dev/null || [ "$SECONDS" -ge "$nTimeout" ]; then
        echo "Failed to start Xvfb."
        exit 1
    fi

    sleep 0.1
done

export DISPLAY=":$nDisplay"

dbus-run-session -- bash -c '
    "$2" &
    pServer=$!

    "$1" &
    pClient=$!

    cleanup ()
    {
        if [ -n "$pClient" ]; then
            kill "$pClient" 2>/dev/null
            wait "$pClient" 2>/dev/null
        fi

        if [ -n "$pServer" ]; then
            kill "$pServer" 2>/dev/null
            wait "$pServer" 2>/dev/null
        fi
    }

    trap cleanup EXIT

    wait -n -p pFinished "$pClient" "$pServer"
    nResult=$?

    if [ "$pFinished" = "$pClient" ]; then
        pClient=""

    else
        pServer=""
    fi

    if [ "$nResult" -ne 0 ]; then
        exit "$nResult"
    fi

    if [ -n "$pClient" ]; then
        wait "$pClient"
        nResult=$?
        pClient=""

    else
        wait "$pServer"
        nResult=$?
        pServer=""
    fi

    exit "$nResult"
' bash "$1" "$2"
