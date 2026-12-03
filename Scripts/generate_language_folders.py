import os
import sys
import json
import argparse
import configparser
from pathlib import Path

parser = argparse.ArgumentParser(description = "FMOD Studio Language Folder Organizer")

parser.add_argument("-b", "--banksdir", type=str, help="Root folder of the banks where FMOD Studio built it (i.e MyProject/Assets/FMOD/Banks)")
parser.add_argument("-l", "--localeinfo", type=str, help="File that contains the exported FMOD Audio Tables in JSON format")
parser.add_argument("--default-lang", type=str, default="", help="Set Language from code as default, not the first one")
parser.add_argument("--platforms", type=str, nargs='+', default=["Desktop", "Mobile"], help="space-separated FMOD Platform subfolders, default are 'Desktop Mobile'")
args = parser.parse_args()

provided_args = sum(bool(val) for val in vars(args).values())
if provided_args < 2:
    parser.print_help();
    sys.exit(1)

if not os.path.isdir(args.banksdir):
    print(f"Banks directory '{args.banksdir}' doesn't exist, exiting.")
    sys.exit(1)

if not os.path.isfile(args.localeinfo):
    print(f"Locale file '{args.localeinfo}' doesn't exist or is not a file. exiting'")
    sys.exit(1)


bankPlatformDirs = args.platforms

localesTable = None
with open(args.localeinfo, "r", encoding="utf-8") as file:
    localesTable = json.load(file)

if localesTable is None:
    print("Locale File is bad or corrupt. exiting")
    syus.exit(1)


defaultLang = localesTable[0];
if args.default_lang:
    for locale in localesTable:
        if locale["code"] == args.default_lang:
            defaultLang = args.default_lang
            break

for platform in bankPlatformDirs:
    basePath = Path(args.banksdir) / platform
    if not os.path.isdir(basePath):
        print(f"Bank directory '{basePath}' doesnt exist, skipping")
        continue

    if not any(basePath.iterdir()):
        print(f"Bank directory {basePath} is empty, skipping")
        continue

    for locale in localesTable:
        localeFolder = basePath / locale["code"]
        localeFolder.mkdir(parents=True, exist_ok=True)

        entry = f"*_{locale["code"]}.bank"
        bankFiles = list(basePath.glob(entry));
        for bank in bankFiles:
            targetbank = localeFolder / (bank.name.replace(f"_{locale["code"]}", ""))
            bank.replace(targetbank)
            print(f"{bank} moved to {targetbank}")

#Create an ini file for the available languages to be later read by AudioEngineFMOD:
rootPath = Path(args.banksdir)
rootPath = rootPath.parent

jsonPath = rootPath / "Languages.json"
rootObject = {
    "default": defaultLang["name"],
    "languages": localesTable
}

with open(jsonPath, "w") as outf:
    json.dump(rootObject, outf, indent=4)

print(f"Languages file written at {jsonPath}")
