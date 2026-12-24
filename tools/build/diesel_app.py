# SPDX-License-Identifier: GPL-3.0-only
# build a page of platform/diesel with its reader and session log
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

ROOT = Path(__file__).resolve().parents[2]
PROGRAMS = ("nbt_sport", "nbt_log")
PAGE = ("page.cpp", "visit.cpp", "subscriptions.cpp", "reports.cpp", "tick.cpp", "task.cpp", "popup.cpp", "settings.cpp")


# the panel of an app, with the folders its layout imports from
def panel(app):
    sys.path[:0] = [str(app / "panel"), str(ROOT / "platform/diesel/panel"), str(ROOT / "platform/sport-page/panel"),
                    str(ROOT / "tools/build")]
    from layout import Panel
    return Panel()


def resources(app, name, labels, stage):
    drawn = panel(app)
    from idrive_page import build_images, write_texts
    build_images(stage / f"{name}_ALL_Images.zip", drawn.generate(stage / f"{name}.xml"))
    write_texts(stage / f"{name}_ALL_Texts.zip", labels, stage / f"{name}.xml")
    shutil.copyfile(app / f"page/{name}.manifest", stage / f"{name}.manifest")


def programs(app, name, args, stage, out):
    from idrive_page import build_library, write_symbols
    from session_log import build_session_log
    sources = [app / "page/entry.cpp", app / "reader/files.cpp", *(ROOT / "platform/sport-page" / f for f in PAGE)]
    sources += ["-DSPORT_PAGE_CHANNELS=sport::channelCount", "-DSPORT_PAGE_RAW_LIMIT=0xFFFFFFFFu"]
    library = stage / f"lib{name}.so"
    nm, providers = build_library(args, library, sources)
    write_symbols(library, nm, providers, stage / "symbols.txt")
    reader = [ROOT / "platform/sport-reader/build.py", "--files", app / "reader/files.cpp", "--out", out / "reader"]
    subprocess.run([sys.executable, "-B", *reader], cwd=ROOT, check=True)
    shutil.copyfile(out / "reader/nbt_sport", stage / "nbt_sport")
    build_session_log(stage / "nbt_log")


def package(name, stage, folder):
    payload = folder / "payload"
    payload.mkdir(exist_ok=True)
    with ZipFile(folder / f"{name}.zip", "w") as archive:
        for path in sorted(stage.iterdir()):
            if path.name != "symbols.txt":
                info = ZipInfo(f"{name}/" + path.name)
                info.create_system = 3
                info.external_attr = (0o100755 if path.name in PROGRAMS else 0o100644) << 16
                archive.writestr(info, path.read_bytes(), compress_type=ZIP_DEFLATED)
            path.replace(payload / path.name)
    print(folder / f"{name}.zip")


def build(app, name, labels):
    parser = argparse.ArgumentParser()
    parser.add_argument("--fw", type=Path, default=ROOT / "local/hmi-libs", help="two Classic framework libraries")
    parser.add_argument("--resources", action="store_true", help="only the images, texts and description; needs no QNX")
    args = parser.parse_args()
    out = ROOT / "build" / app.name
    folder = out / "page"
    folder.mkdir(exist_ok=True, parents=True)
    if args.resources:
        payload = folder / "payload"
        payload.mkdir(exist_ok=True)
        return resources(app, name, labels, payload)
    import qnx_toolchain as qnx
    args.fw, args.sdp = args.fw.resolve(), qnx.sdp_root()
    qnx.use_toolchain()
    os.environ["TMP"] = os.environ["TEMP"] = str(folder)
    with tempfile.TemporaryDirectory(dir=folder) as temp:
        stage = Path(temp)
        resources(app, name, labels, stage)
        programs(app, name, args, stage, out)
        package(name, stage, folder)
