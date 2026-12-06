#!/usr/bin/env python3
"""Launch the built app, wait for rendered frames, and capture a simulator screenshot."""
import argparse
import json
from pathlib import Path
import platform
import subprocess
import time


def run(*command):
    print('+ ' + ' '.join(map(str, command)), flush=True)
    return subprocess.run(command, check=True, text=True, stdout=subprocess.PIPE).stdout.strip()


def find_device(device_name, runtime):
    devices = json.loads(run('xcrun', 'simctl', 'list', 'devices', 'available', '--json'))
    runtime_id = 'com.apple.CoreSimulator.SimRuntime.iOS-' + runtime.replace('.', '-')
    for device in devices['devices'].get(runtime_id, []):
        if device['name'] == device_name and device['isAvailable']:
            return device
    raise RuntimeError(f'No available {device_name} with iOS {runtime}. See simctl list devices available.')


def wait_for_frames(marker):
    deadline = time.monotonic() + 60
    while time.monotonic() < deadline:
        if marker.exists() and marker.read_text() == 'rendered':
            return
        time.sleep(1)
    raise RuntimeError('The app did not confirm rendered frames within 60 seconds.')


def capture_app(device, app, output):
    bundle_id = run('/usr/libexec/PlistBuddy', '-c', 'Print :CFBundleIdentifier', str(app / 'Info.plist'))
    udid = device['udid']
    run('xcrun', 'simctl', 'install', udid, str(app))
    container = Path(run('xcrun', 'simctl', 'get_app_container', udid, bundle_id, 'data'))
    marker = container / 'Documents' / 'simulator-ready'
    marker.unlink(missing_ok=True)
    run('xcrun', 'simctl', 'launch', '--terminate-running-process', udid, bundle_id, '--smoke')
    wait_for_frames(marker)
    run('xcrun', 'simctl', 'io', udid, 'screenshot', str(output / 'coordinates.png'))
    run('xcrun', 'simctl', 'terminate', udid, bundle_id)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--device', default='iPhone 16')
    parser.add_argument('--runtime', default='26.2')
    parser.add_argument('--app', type=Path, default=Path('build-ios-simulator/Debug-iphonesimulator/pocket_tasks.app'))
    parser.add_argument('--output', type=Path, default=Path('build-ios-simulator/artifacts'))
    args = parser.parse_args()
    if platform.system() != 'Darwin':
        parser.error('This command requires macOS with Xcode.')
    if not args.app.is_dir():
        parser.error(f'App bundle not found: {args.app}. Run just ios-build-local first.')
    args.output.mkdir(parents=True, exist_ok=True)
    device = find_device(args.device, args.runtime)
    (args.output / 'device.json').write_text(json.dumps(device, indent=2) + '\n')
    booted_here = device['state'] != 'Booted'
    try:
        if booted_here:
            run('xcrun', 'simctl', 'boot', device['udid'])
        run('xcrun', 'simctl', 'bootstatus', device['udid'], '-b')
        capture_app(device, args.app.resolve(), args.output.resolve())
    finally:
        if booted_here:
            run('xcrun', 'simctl', 'shutdown', device['udid'])
    print('Simulator smoke test passed; screenshot: ' + str(args.output / 'coordinates.png'))


if __name__ == '__main__':
    main()
