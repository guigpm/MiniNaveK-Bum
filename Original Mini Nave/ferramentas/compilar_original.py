#!/usr/bin/env python3
"""Recompila a cópia histórica Win32 e monta um pacote com os dados da versão 1.0."""

import argparse
import os
from pathlib import Path, PureWindowsPath
import subprocess
import sys
from tempfile import TemporaryDirectory
from zipfile import BadZipFile, ZipFile

from extrair_original import read_payload


def wine_path(path):
    return "Z:" + str(path.resolve()).replace("/", "\\")


def compile_objects(args, sources, sdk, work):
    # /c mantém toda a compilação no cl.exe e deixa a ligação a cargo do lld-link.
    compiler = args.msvc / "bin/Hostx86/x86/cl.exe"
    includes = [sdk / "include", args.msvc / "include"]
    includes.extend(args.windows_sdk / "Include" / args.sdk_version / part
                    for part in ("ucrt", "shared", "um"))
    args.prefix.mkdir(parents=True, exist_ok=True)
    env = {
        **os.environ,
        "INCLUDE": ";".join(map(wine_path, includes)),
        "STEAM_COMPAT_CLIENT_INSTALL_PATH": str(args.steam),
        "STEAM_COMPAT_DATA_PATH": str(args.prefix),
        "SteamAppId": "0",
        "SteamGameId": "0",
        "WINEDLLOVERRIDES": "mscoree,mshtml=",
        "WINEDEBUG": "-all",
        "PROTON_LOG": "1",
        "PROTON_LOG_DIR": str(work),
    }
    command = [
        args.proton / "proton", "runinprefix", compiler,
        "/nologo", "/c", "/O2", "/EHsc", "/MT", "/Zc:strictStrings-",
        "/source-charset:.1252", "/execution-charset:.1252",
        "/D_CRT_SECURE_NO_WARNINGS", "/DWIN32", "/DNDEBUG",
        *map(wine_path, sources),
    ]
    try:
        subprocess.run(command, cwd=work, env=env, check=True, timeout=120)
    except (subprocess.CalledProcessError, subprocess.TimeoutExpired):
        proton_log = work / "steam-0.log"
        if proton_log.is_file():
            print("\n".join(proton_log.read_text(errors="replace").splitlines()[-30:]),
                  file=sys.stderr)
        raise
    objects = [work / source.with_suffix(".obj").name for source in sources]
    if any(not obj.is_file() for obj in objects):
        raise ValueError("O compilador deixou objetos Win32 pendentes.")
    return objects


def link_executable(args, sdk, work, objects):
    win_libs = args.windows_sdk / "Lib" / args.sdk_version
    libraries = [sdk / "lib", args.msvc / "lib/x86",
                 win_libs / "ucrt/x86", win_libs / "um/x86"]
    executable = work / "Mini Nave K-Bum.exe"
    # O SDLmain do SDK é anterior ao SafeSEH. Force a inclusão das rotinas que
    # ele importava da CRT antiga para resolvê-las na CRT estática atual.
    command = [
        args.linker, "/nologo", "/machine:x86", "/subsystem:console",
        "/manifest:no", "/safeseh:no", f"/out:{executable}",
        *(f"/libpath:{path}" for path in libraries),
        *(f"/nodefaultlib:{name}.lib"
          for name in ("LIBCMT", "OLDNAMES", "uuid", "MSVCRT", "kernel32")),
        *(f"/include:_{name}" for name in ("remove", "fgetc", "setbuf", "setvbuf", "freopen")),
        *objects,
        "SDL.lib", "SDLmain.lib", "SDL_image.lib", "SDL_mixer.lib", "OpenGL32.Lib",
        "libcmt.lib", "oldnames.lib", "Uuid.Lib", "kernel32.Lib", "User32.Lib",
    ]
    subprocess.run(command, cwd=work, check=True)
    return executable.read_bytes()


def main():
    original = Path(__file__).resolve().parents[1]
    archive = original.parent / "OLD - Mini Nave"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--proton", required=True, type=Path, help="Diretório do Proton Experimental.")
    parser.add_argument("--msvc", required=True, type=Path, help="Diretório VC/Tools/MSVC/<versão>.")
    parser.add_argument("--windows-sdk", required=True, type=Path, help="Diretório Windows Kits/10.")
    parser.add_argument("--sdk-version", required=True, help="Versão nos diretórios Include e Lib.")
    parser.add_argument("--steam", type=Path, default=Path.home() / ".steam/steam")
    parser.add_argument("--prefix", type=Path, default=original / ".proton-build")
    parser.add_argument("--linker", default="lld-link")
    parser.add_argument("--sdk-sdl", type=Path, default=archive / "SDL_VC_PUC(2).zip")
    parser.add_argument("--instalador", type=Path, default=archive / "Mini Nave K-Bum 1.0.exe")
    parser.add_argument("--destino", type=Path, default=original / "build")
    args = parser.parse_args()
    for name in ("proton", "msvc", "windows_sdk", "steam", "prefix", "destino"):
        setattr(args, name, getattr(args, name).resolve())

    try:
        if args.destino.exists():
            raise FileExistsError(f"O destino já existe: {args.destino}")
        files = read_payload(args.instalador)
        sources = sorted((original / "codigo").glob("*.cpp"))
        with TemporaryDirectory(prefix="mininave-win32-") as directory:
            work = Path(directory)
            sdk = work / "sdk"
            with ZipFile(args.sdk_sdl) as zipped:
                members = [name for name in zipped.namelist()
                           if name.startswith(("include/", "lib/"))]
                zipped.extractall(sdk, members)
            files[PureWindowsPath("Mini Nave K-Bum.exe")] = link_executable(
                args, sdk, work, compile_objects(args, sources, sdk, work)
            )
        # A fonte de Bruno usa o nome antigo para a camada de vidro do menu.
        glass = PureWindowsPath("graficos/botaomenuvid.png")
        files[glass.with_name("vidro.png")] = files[glass]
        args.destino.mkdir(parents=True, exist_ok=False)
        for name, content in files.items():
            output = args.destino.joinpath(*name.parts)
            output.parent.mkdir(parents=True, exist_ok=True)
            output.write_bytes(content)
    except (OSError, ValueError, BadZipFile, subprocess.SubprocessError) as error:
        parser.exit(1, f"Falha no build: {error}\n")

    print(f"Build Win32 em {args.destino}")


if __name__ == "__main__":
    main()
