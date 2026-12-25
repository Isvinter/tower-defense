"""Set the UE 5.9 Linux editor language and number formatting to English (US)."""

import os
import re
import shutil
import tempfile
from pathlib import Path


def english_settings(data: str) -> str:
    # Keep Unreal's repeated keys, comments and other sections verbatim.
    newline = "\r\n" if "\r\n" in data else "\n"
    settings = ["Language=en-US", "Locale=en-US"]
    lines = data.splitlines(keepends=True)
    result = []
    in_section = found = False
    for line in lines:
        if line.strip().startswith("["):
            in_section = line.strip().casefold() == "[internationalization]"
            if in_section:
                if found:
                    raise ValueError("Mehrere Internationalization-Abschnitte gefunden.")
                found = True
                result.append(line.rstrip("\r\n") + newline)
                result.extend(key + newline for key in settings)
                continue
        if in_section and re.match(r"^\s*(Language|Locale|Culture)\s*=", line, re.I):
            continue
        result.append(line)
    if not found:
        if data and not data.endswith(("\r", "\n")):
            result.append(newline)
        result.append(newline.join(["[Internationalization]", *settings, ""]))
    return "".join(result)


def main():
    path = Path.home() / ".config/Epic/UnrealEngine/5.9/Saved/Config/LinuxEditor/EditorSettings.ini"
    if path.is_symlink() or not path.is_file():
        raise SystemExit(f"Keine reguläre Einstellungsdatei gefunden unter {path}")
    original = path.read_bytes()
    encoding = "utf-8-sig" if original.startswith(b"\xef\xbb\xbf") else "utf-8"
    updated = english_settings(original.decode(encoding)).encode(encoding)
    if updated == original:
        print("Unreal Editor 5.9 verwendet bereits Englisch (USA).")
        return
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as tmp:
        tmp.write(updated)
    pending = Path(tmp.name)
    try:
        shutil.copymode(path, pending)
        with tempfile.NamedTemporaryFile(dir=path.parent, prefix=path.name + ".", suffix=".bak",
                                         delete=False) as backup:
            backup.write(original)
        print(f"Sicherung unter {backup.name}")
        if path.read_bytes() != original:
            raise SystemExit("Datei wurde parallel geändert. Bitte den Editor schließen und erneut starten.")
        os.replace(pending, path)
    finally:
        pending.unlink(missing_ok=True)
    print("Unreal Editor 5.9 verwendet ab dem nächsten Start Englisch (USA).")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as error:
        raise SystemExit(f"Einstellungen unverändert. {error}") from error
