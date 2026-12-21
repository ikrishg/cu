#!/usr/bin/env python3
"""Render a Ghostty-style terminal window PNG from a command run or a transcript."""

from __future__ import annotations

import argparse
import os
import socket
import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

TITLEBAR_H = 53
PAD_X = 16
PAD_Y = 14
FONT_SIZE = 13
LINE_GAP = 5
WIDTH = 1080
RADIUS = 12

TITLEBAR = (34, 34, 44)
BG = (24, 24, 32)
FG = (232, 234, 240)
TITLE_FG = (156, 158, 166)
PROMPT_USER = (138, 226, 152)
PROMPT_REST = (130, 170, 255)
DOT_RED = (255, 95, 86)
DOT_YELLOW = (255, 189, 46)
DOT_GREEN = (39, 201, 63)


def load_font() -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    try:
        return ImageFont.truetype("/System/Library/Fonts/Menlo.ttc", FONT_SIZE)
    except OSError:
        return ImageFont.load_default()


def line_height(font: ImageFont.FreeTypeFont | ImageFont.ImageFont) -> int:
    box = font.getbbox("Ay")
    return box[3] - box[1] + LINE_GAP


def prompt_prefix() -> str:
    user = os.environ.get("USER", "krishg")
    host = socket.gethostname().split(".")[0] or "macbook"
    return f"{user}@{host}"


def draw_prompt(
    draw: ImageDraw.ImageDraw,
    x: int,
    y: int,
    command: str,
    font: ImageFont.FreeTypeFont | ImageFont.ImageFont,
) -> None:
    user_host = prompt_prefix()
    parts: list[tuple[str, tuple[int, int, int]]] = [
        (user_host, PROMPT_USER),
        (" cu % ", PROMPT_REST),
        (command, FG),
    ]
    cx = x
    for text, color in parts:
        draw.text((cx, y), text, fill=color, font=font)
        cx += int(draw.textlength(text, font=font))


def draw_window(
    lines: list[str],
    title_name: str,
    command: str,
    out_path: Path,
) -> None:
    font = load_font()
    lh = line_height(font)
    body_lines = 1 + len(lines)
    height = TITLEBAR_H + PAD_Y * 2 + lh * body_lines + PAD_Y

    img = Image.new("RGBA", (WIDTH, height), (0, 0, 0, 0))
    mask = Image.new("L", (WIDTH, height), 0)
    mask_draw = ImageDraw.Draw(mask)
    mask_draw.rounded_rectangle((0, 0, WIDTH - 1, height - 1), RADIUS, fill=255)

    base = Image.new("RGBA", (WIDTH, height), BG + (255,))
    draw = ImageDraw.Draw(base)
    draw.rectangle((0, 0, WIDTH, TITLEBAR_H), fill=TITLEBAR)

    for cx, color in ((22, DOT_RED), (48, DOT_YELLOW), (74, DOT_GREEN)):
        draw.ellipse((cx - 7, 19, cx + 7, 33), fill=color)

    title = f"ghostty — {title_name}"
    title_w = draw.textlength(title, font=font)
    draw.text(((WIDTH - title_w) / 2, 18), title, fill=TITLE_FG, font=font)

    y = TITLEBAR_H + PAD_Y
    draw_prompt(draw, PAD_X, y, command, font)
    y += lh

    for line in lines:
        draw.text((PAD_X, y), line.rstrip("\n"), fill=FG, font=font)
        y += lh

    composed = Image.new("RGBA", (WIDTH, height), (0, 0, 0, 0))
    composed.paste(base, mask=mask)
    composed.convert("RGB").save(out_path)


def run_command(command: str, stdin_path: Path | None) -> str:
    stdin = stdin_path.open("rb") if stdin_path else None
    proc = subprocess.run(
        command,
        shell=True,
        stdin=stdin,
        capture_output=True,
        text=True,
    )
    if stdin:
        stdin.close()
    if proc.returncode != 0 and not proc.stdout:
        sys.stderr.write(proc.stderr)
        raise SystemExit(proc.returncode)
    return proc.stdout


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--title", help="Filename shown in the title bar")
    parser.add_argument("--command", help="Shell command to run (stdin optional)")
    parser.add_argument("--stdin-file", type=Path)
    parser.add_argument("--transcript", type=Path, help="Use existing program output")
    args = parser.parse_args()

    if not args.transcript and not args.command:
        parser.error("--command or --transcript is required")

    title_name = args.title or "terminal"
    if args.command and not args.title:
        title_name = Path(args.command.split()[-1]).name

    if args.transcript:
        output = args.transcript.read_text()
        command = args.command or title_name
    else:
        command = args.command or ""
        output = run_command(command, args.stdin_file)

    lines = output.splitlines()
    draw_window(lines, title_name, command, args.output)


if __name__ == "__main__":
    main()