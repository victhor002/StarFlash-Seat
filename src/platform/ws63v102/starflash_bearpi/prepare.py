"""Configure a fresh, isolated sdkv102 copy for the BearPi boot probe."""

import argparse
import hashlib
import shutil
import tempfile
from pathlib import Path


def checked_text(path, expected):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != expected:
        raise SystemExit(f"Review changed SDK configuration before adapting {path}")
    return data.decode()


def prepare(sdk):
    if sdk.is_symlink() or sdk.resolve().name != "sdkv102":
        raise SystemExit("Expected an isolated sdkv102 directory")
    target = sdk / "build/config/target_config/ws63"
    config = target / "config.py"
    menu = target / "menuconfig/acore/ws63_liteos_app.config"
    ohos = sdk / "libs_url/ws63/cmake/ohos.cmake"
    custom = sdk / "application/samples/custom"
    for path in (sdk / "output", sdk / "interim_binary/ws63/libs/ohos", custom):
        if path.exists() or path.is_symlink():
            raise SystemExit(f"Expected a fresh copy without {path}")
    for path in (config, menu, ohos, custom):
        if path.resolve() != path.absolute():
            raise SystemExit(f"Unexpected symlink in {path}")

    # Match the 069 inputs before changing only the native app target.
    targets = checked_text(config, "fa0da31ec57a7a93ba12fe65b0be6a8a38f1cd1661f1cb5e54019fdc60b2fc6c")
    libraries = checked_text(ohos, "813549ed4ab3cb6bc014a25a14ff06d60688cd4e21604bb9738511c6ea1aa9b5")
    options = checked_text(menu, "ccf76121ba000d867b9db7980a150c0bebac7b75d615037c0b01469dcd29a461")
    start = targets.index("            'ohos_adapt',")
    end = targets.index("            'xo_trim_port',", start)
    targets = targets[:start] + '            "cjson",\n' + targets[end:]
    targets = targets.replace('            "starflash_seat",\n', '')
    start = libraries.index("set(COMPONENT_LIST", libraries.index("elseif("))
    end = libraries.index("endif()", start)
    libraries = libraries[:start] + "    set(COMPONENT_LIST)\n" + libraries[end:]
    options = options.replace("CONFIG_DYNAMIC_UART_ID_BINDDING=y",
                              "# CONFIG_DYNAMIC_UART_ID_BINDDING is not set")
    start = options.index("CONFIG_MIDDLEWARE_SUPPORT_LFS=y")
    end = options.index("\n\n", start)
    options = options[:start] + "# CONFIG_MIDDLEWARE_SUPPORT_LFS is not set" + options[end:]

    with tempfile.TemporaryDirectory(dir=sdk) as temp:
        staging = Path(temp)
        app_files = ("bearpi_boot.c", "bearpi_boot.ld", "CMakeLists.txt")
        for name in app_files:
            shutil.copyfile(Path(__file__).with_name(name), staging / name)
        changes = {config: targets, ohos: libraries, menu: options}
        for path, text in changes.items():
            (staging / path.name).write_text(text)
            shutil.copymode(path, staging / path.name)

        custom.mkdir()
        replaced = []
        try:
            for path in changes:
                shutil.copy2(path, staging / (path.name + ".original"))
                (staging / path.name).replace(path)
                replaced.append(path)
            for name in app_files:
                (staging / name).replace(custom / name)
        except OSError:
            for path in replaced:
                (staging / (path.name + ".original")).replace(path)
            shutil.rmtree(custom)
            raise


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sdk", type=Path)
    prepare(parser.parse_args().sdk)
