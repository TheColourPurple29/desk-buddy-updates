"""Run by the automatic build. Checks the two finished programs, then writes what Buddy and the install page read.

  python tools/publish.py <folder with c3/ and s3/> [--check]     --check: look, but don't write anything
"""
import hashlib, json, os, re, shutil, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
#        chip number inside a program, Buddy's name for the board, the note he reads, chip name, most a program can be
BOARDS = {"c3": (5, "desk-buddy-c3", "buddy.json", "ESP32-C3", 0x1E0000), "s3": (9, "desk-buddy-s3", "buddy-s3.json", "ESP32-S3", 0x300000)}
PARTS = [("bootloader", 0), ("partitions", 0x8000), ("boot_app0", 0xE000), ("app", 0x10000)]


def ver(v):
    return [int(x) for x in re.findall(r"\d+", v)]


def main():
    out, check = sys.argv[1], "--check" in sys.argv
    src = open(os.path.join(ROOT, "Desk_Buddy_C3", "Desk_Buddy_C3.ino"), encoding="utf-8").read()
    version = re.search(r'#define\s+DESK_BUDDY_VERSION\s+"([\d.]+)"', src).group(1)
    if not re.search(r'#define\s+WIFI_PASSWORD\s+"YOUR_WIFI_PASSWORD"', src):
        sys.exit("A Wi-Fi password is typed into the sketch. This is public, so nothing is published.")
    for b, (chip, name, note, label, room) in BOARDS.items():
        app = open(os.path.join(out, b, "app.bin"), "rb").read()
        if app[0] != 0xE9 or int.from_bytes(app[12:14], "little") != chip:
            sys.exit(f"{label}: that program is for another chip")
        if ("DBFW:" + version).encode() + b"\0" not in app:
            sys.exit(f"{label}: that program isn't version {version}")
        if len(app) > room:
            sys.exit(f"{label}: too big, {len(app)} of {room} bytes")
        print(f"{label}: version {version}, {len(app)} of {room} bytes ({100 * len(app) // room}% full), sha256 {hashlib.sha256(app).hexdigest()[:16]}")
        for p, _ in PARTS:
            assert os.path.getsize(os.path.join(out, b, p + ".bin")) > 0
    if check:
        return
    try:
        live = json.load(open(os.path.join(ROOT, "buddy.json")))["version"]
    except (OSError, ValueError, KeyError):
        live = "0"
    if ver(version) <= ver(live):
        print(f"{live} is already out, so {version} isn't published. Raise DESK_BUDDY_VERSION for a new one.")
        return
    # Each version has its own file name, so a half-updated download can never mix an old program with a new note.
    fw = os.path.join(ROOT, "docs", "firmware")
    shutil.rmtree(fw, ignore_errors=True)
    builds = []
    for b, (_, name, note, label, _) in BOARDS.items():
        os.makedirs(os.path.join(fw, b))
        parts = []
        for p, at in PARTS:
            f = f"Desk_Buddy_{b.upper()}-{version}.bin" if p == "app" else p + ".bin"
            shutil.copyfile(os.path.join(out, b, p + ".bin"), os.path.join(fw, b, f))
            parts.append({"path": f"firmware/{b}/{f}", "offset": at})
        builds.append({"chipFamily": label, "parts": parts})
        with open(os.path.join(ROOT, note), "w") as h:
            json.dump({"board": name, "version": version, "file": f"docs/firmware/{b}/Desk_Buddy_{b.upper()}-{version}.bin"}, h, indent=2)
            h.write("\n")
    with open(os.path.join(ROOT, "docs", "manifest.json"), "w") as h:      # (new_install_prompt_erase: ask, or it would wipe him without asking)
        json.dump({"name": "Desk Buddy", "version": version, "new_install_prompt_erase": True, "new_install_improv_wait_time": 0, "builds": builds}, h, indent=2)
        h.write("\n")
    print(f"{version} is ready to go out")
    if os.environ.get("GITHUB_OUTPUT"):
        open(os.environ["GITHUB_OUTPUT"], "a").write(f"new={version}\n")


main()
