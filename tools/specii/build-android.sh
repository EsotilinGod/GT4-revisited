#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
cd "$root"
sh android/fetch-sdl.sh
(
    cd android
    sh ./gradlew --no-daemon :app:assembleDebug "$@"
)

apk=android/app/build/outputs/apk/debug/app-debug.apk
output=android/app/build/outputs/apk/debug/gt4r-specii-pilot.apk
cp "$apk" "$output"
printf '%s\n' "$root/$output"
