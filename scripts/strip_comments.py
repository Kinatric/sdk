# Copyright (c) 2026 Chengdu NavBot Technology Co., Ltd.
# SPDX-License-Identifier: GPL-3.0-or-later
"""Remove comments from release copies while retaining the source bytes around them."""

from functools import cache
from pathlib import Path
import re
import sys


CXX_EXTENSIONS = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx", ".inl", ".idl"}
NEWLINE = re.compile(rb"\r\n|[\n\r]")
SINGLE_FILE_PARSE = 0x400  # CXTranslationUnit_SingleFileParse
HEADER_DIRECTIVES = {"include", "include_next", "import", "embed"}
HEADER_OPERATORS = {"__has_include", "__has_include_next", "__has_embed"}

# A CMake bracket may start a bracket argument or, with '#', a bracket comment.
CMAKE_BRACKET = re.compile(rb"(?P<comment>#)?\[(?P<delimiter>=*)\[")
CMAKE_QUOTED = re.compile(rb'"(?:[^"\\]|\\[\s\S])*"')
CMAKE_SEPARATOR = re.compile(rb"[ \t\r\n()]+")
CMAKE_MAKE_VAR = rb"\$\([A-Za-z0-9_]*\)"
CMAKE_UNQUOTED_CHAR = rb'[^ \t\r\n()#\\"\[=]|\\[^\r\n]'
CMAKE_LEGACY_PART = (
    rb"(?:" + CMAKE_MAKE_VAR + rb"|" + CMAKE_UNQUOTED_CHAR
    + rb'|"(?:' + CMAKE_MAKE_VAR + rb"|" + CMAKE_UNQUOTED_CHAR + rb'|[ \t\[=])*")'
)
CMAKE_UNQUOTED = re.compile(
    rb"(?:" + CMAKE_MAKE_VAR + rb"|" + CMAKE_UNQUOTED_CHAR + rb"|=|\[=*" + CMAKE_LEGACY_PART
    + rb")(?:" + CMAKE_LEGACY_PART + rb"|[\[=])*|\["
)


@cache
def clang_lexer():
    local_tools = Path(__file__).resolve().parents[1] / ".deps/release-tools"
    if local_tools.is_dir():
        sys.path.insert(0, str(local_tools))
    try:
        from clang import cindex
    except ImportError as error:
        raise RuntimeError(
            "Install the release tools with: python -m pip install "
            "-r scripts/requirements-release.txt --target .deps/release-tools"
        ) from error
    try:
        return cindex, cindex.Index.create()
    except cindex.LibclangError as error:
        raise RuntimeError(f"Could not load the release libclang: {error}") from error


def cpp_tokens(source, suffix):
    bindings, index = clang_lexer()
    filename = "kinatric release input" + suffix
    language = ["-x", "c", "-std=c17"] if suffix == ".c" else ["-x", "c++", "-std=c++17"]
    unit = index.parse(
        filename,
        args=[*language, "-nostdinc", "-fms-extensions"],
        unsaved_files=[(filename, source)],
        options=SINGLE_FILE_PARSE,
    )
    # clang_tokenize reads the raw file range, including inactive preprocessor branches.
    return unit.get_tokens(extent=unit.get_extent(filename, (0, len(source))))


def comment_space(comment, continuation=b""):
    # Retain physical line numbers. A C/C++ comment is one logical space, including
    # across any internal newlines in a block comment or a spliced line comment.
    return b" " + b"".join(continuation + match[0] for match in NEWLINE.finditer(comment))


def angle_header_end(source, start):
    """Find the '>' on the same preprocessing line as an angle header name."""
    closing = source.find(b">", start)
    if closing < 0:
        return -1
    for newline in NEWLINE.finditer(source, start, closing):
        if not source[start:newline.start()].rstrip(b" \t\v\f").endswith(b"\\"):
            return -1
        start = newline.end()
    return closing


def cpp(source, suffix):
    bindings, _ = clang_lexer()
    signature = []
    parts = []
    copied = 0
    header_end = -1
    for token in cpp_tokens(source, suffix):
        if token.kind == bindings.TokenKind.COMMENT:
            start, end = token.location.offset, token.extent.end.offset
            if not copied <= start < end <= len(source):
                raise ValueError("Clang reported an invalid comment range")
            if start < header_end:
                raise ValueError("comment-like text inside an angle header name")
            parts.extend((source[copied:start], comment_space(source[start:end], b"\\")))
            copied = end
            continue

        spelling = token.spelling
        if spelling == "<" and len(signature) >= 2:
            before, after = signature[-2][1], signature[-1][1]
            if (before == "#" and after in HEADER_DIRECTIVES) or (before in HEADER_OPERATORS and after == "("):
                # Clang's raw token stream does not enter include-filename mode.
                header_end = angle_header_end(source, token.extent.end.offset)
        signature.append((token.kind, spelling))

    if not parts:
        return source
    parts.append(source[copied:])
    stripped = b"".join(parts)
    after = [(token.kind, token.spelling) for token in cpp_tokens(stripped, suffix)]
    if signature != after:
        raise ValueError("removing comments changed the C/C++ token stream")
    return stripped


def cmake(source):
    parts = []
    copied = offset = 0
    while offset < len(source):
        bracket = CMAKE_BRACKET.match(source, offset)
        if bracket:
            closer = b"]" + bracket["delimiter"] + b"]"
            end = source.find(closer, bracket.end())
            if end < 0:
                raise ValueError("unterminated CMake bracket")
            end += len(closer)
            if bracket["comment"]:
                parts.extend((source[copied:offset], comment_space(source[offset:end])))
                copied = end
            offset = end
            continue
        if source[offset:offset + 1] == b"#":
            newline = NEWLINE.search(source, offset)
            end = newline.start() if newline else len(source)
            parts.append(source[copied:offset])
            copied = offset = end
            continue

        token = (CMAKE_SEPARATOR.match(source, offset) or CMAKE_QUOTED.match(source, offset)
                 or CMAKE_UNQUOTED.match(source, offset))
        if not token:
            raise ValueError(f"unrecognized CMake syntax at byte {offset}")
        offset = token.end()

    parts.append(source[copied:])
    return b"".join(parts)


def release_bytes(path: Path):
    suffix = path.suffix.lower()
    # Keep the original newline encoding and UTF-8 BOM in shipped files.
    try:
        if path.name == "CMakeLists.txt" or suffix == ".cmake":
            source = path.read_bytes()
            bom = b"\xef\xbb\xbf"
            return bom + cmake(source[len(bom):]) if source.startswith(bom) else cmake(source)
        if suffix in CXX_EXTENSIONS:
            return cpp(path.read_bytes(), suffix)
    except ValueError as error:
        raise ValueError(f"{path}: {error}") from error
    return None
