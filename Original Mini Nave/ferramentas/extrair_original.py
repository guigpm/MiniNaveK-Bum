#!/usr/bin/env python3
"""Recupera os arquivos de dados do instalador arquivado do Mini Nave K-Bum 1.0."""

import argparse
import bz2
import hashlib
import struct
import zlib
from pathlib import Path, PureWindowsPath


INSTALLER_SHA256 = "f80ea013b75ed4d71627ca0a1d1de7be13c4aa71283496440a1698a9c7309957"
FILE_TABLE_OFFSET = 179372
PAYLOAD_OFFSET = 183062
PAYLOAD_FILE_COUNT = 102


def read_payload(installer):
    """Lê a tabela e os blocos Clickteam desta cópia específica."""
    archive = installer.read_bytes()
    if hashlib.sha256(archive).hexdigest() != INSTALLER_SHA256:
        raise ValueError("O SHA-256 do arquivo difere do instalador 1.0 catalogado.")

    table = zlib.decompress(archive[FILE_TABLE_OFFSET:PAYLOAD_OFFSET])
    # A primeira entrada descreve o desinstalador e seus atalhos.
    position = 4 + struct.unpack_from("<I", table, 4)[0]
    files = {}
    while position < len(table):
        entry_length = struct.unpack_from("<I", table, position)[0]
        entry = table[position:position + entry_length]
        if len(entry) != entry_length or entry_length < 65:
            raise ValueError("Entrada inválida na tabela do instalador.")

        size, offset, packed_size = struct.unpack_from("<3I", entry, 24)
        name = PureWindowsPath(entry[64:].split(b"\0", 1)[0].decode("cp1252"))
        if name.anchor or not name.parts or ".." in name.parts or name in files:
            raise ValueError(f"Caminho inválido na tabela: {name}")

        start = PAYLOAD_OFFSET + offset
        block = archive[start:start + packed_size]
        if len(block) != packed_size or block[:1] not in (b"\x01", b"\x02"):
            raise ValueError(f"Bloco inválido para {name}")
        decompress = zlib.decompress if block[0] == 1 else bz2.decompress
        content = decompress(block[1:])
        if len(content) != size:
            raise ValueError(f"Tamanho inesperado para {name}")
        files[name] = content
        position += entry_length

    if len(files) != PAYLOAD_FILE_COUNT:
        raise ValueError("Quantidade de arquivos inesperada no instalador.")
    return files


def main():
    original = Path(__file__).resolve().parents[1]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--instalador",
        type=Path,
        default=original.parent / "OLD - Mini Nave" / "Mini Nave K-Bum 1.0.exe",
    )
    parser.add_argument("--destino", type=Path, default=original / "execucao")
    parser.add_argument(
        "--listar", action="store_true", help="Mostra caminhos, tamanhos e SHA-256 em TSV."
    )
    args = parser.parse_args()

    try:
        files = read_payload(args.instalador)
        if args.listar:
            print("caminho\tbytes\tsha256")
            for name, content in sorted(files.items()):
                print(f"{name.as_posix()}\t{len(content)}\t{hashlib.sha256(content).hexdigest()}")
            return

        # Preserva a configuração e os recordes de uma extração anterior.
        args.destino.mkdir(parents=True, exist_ok=False)
        for name, content in files.items():
            output = args.destino.joinpath(*name.parts)
            output.parent.mkdir(parents=True, exist_ok=True)
            output.write_bytes(content)
    except (OSError, ValueError, zlib.error) as error:
        parser.exit(1, f"Falha na extração: {error}\n")

    print(f"{len(files)} arquivos extraídos para {args.destino}")


if __name__ == "__main__":
    main()
