#!/usr/bin/env python3
"""Merge a Live::Editor "::Save::C++" export (LiveEditorCPP.txt / LiveEditorHPP.txt) into
MainScene.cpp / MainScene.h, replacing only the content between the LIVEEDITOR_*_BEGIN/_END
marker comments. Everything outside those markers (includes, class boilerplate, your own
code added between/around the markers) is left untouched.

Run from this folder after clicking ::Save::C++ in LiveEditor (which now also writes
LiveEditorCPP.txt/LiveEditorHPP.txt here directly):

    python merge_export.py

Caveats (see the marker comments in MainScene.cpp/.h for the same notes):
  - A hand-edit made INSIDE the LIVEEDITOR_INIT block (e.g. commenting out a generated
    setPosition call) is lost on the next merge, since that whole block is replaced.
  - A callback stub's body (LIVEEDITOR_CALLBACK_IMPLS block) is likewise regenerated each
    merge; put real logic in a separate private helper method called from the stub instead.
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent


def parse_cpp_export(text):
    lines = text.splitlines()
    i = 0
    while i < len(lines) and (lines[i].strip().startswith('//') or lines[i].strip() == '...'):
        i += 1

    expected = ['if (!Scene::init())', '{', 'return false;', '}']
    for expect in expected:
        if lines[i].strip() != expect:
            raise ValueError(f"Expected '{expect}' at line {i + 1}, got: {lines[i]!r}")
        i += 1

    while i < len(lines) and (lines[i].strip() == '' or lines[i].strip() == '...'):
        i += 1
    body_start = i

    callbacks_idx = None
    for k in range(body_start, len(lines)):
        if lines[k].strip() == '// AX_CALLBACKs':
            callbacks_idx = k
            break
    if callbacks_idx is None:
        raise ValueError("Could not find '// AX_CALLBACKs' marker in LiveEditorCPP.txt")

    body_lines = lines[body_start:callbacks_idx]
    while body_lines and body_lines[-1].strip() == '':
        body_lines.pop()

    impl_lines = lines[callbacks_idx + 1:]
    while impl_lines and impl_lines[0].strip() == '':
        impl_lines.pop(0)
    while impl_lines and impl_lines[-1].strip() == '':
        impl_lines.pop()

    return body_lines, impl_lines


def parse_hpp_export(text):
    lines = text.splitlines()
    i = 0
    while i < len(lines) and (lines[i].strip().startswith('//') or lines[i].strip() == '...'):
        i += 1
    decl_start = i

    private_idx = None
    for k in range(decl_start, len(lines)):
        if lines[k].strip() == 'private:':
            private_idx = k
            break
    if private_idx is None:
        raise ValueError("Could not find 'private:' marker in LiveEditorHPP.txt")

    decl_lines = lines[decl_start:private_idx]
    while decl_lines and decl_lines[-1].strip() == '':
        decl_lines.pop()

    j = private_idx + 1
    if lines[j].strip() != '...':
        raise ValueError(f"Expected '...' after 'private:' at line {j + 1}, got: {lines[j]!r}")
    j += 1

    member_lines = lines[j:]
    while member_lines and member_lines[0].strip() == '':
        member_lines.pop(0)
    while member_lines and member_lines[-1].strip() == '':
        member_lines.pop()

    return decl_lines, member_lines


def format_body(lines):
    out = []
    for line in lines:
        line = line.replace('<scene>', 'MainScene').strip()
        out.append('    ' + line if line else '')
    return out


def format_callback_impls(lines):
    out = []
    for line in lines:
        line = line.replace('<scene>', 'MainScene')
        line = line.replace('\t', '    ')
        line = line.replace('ax::Object * sender', 'ax::Object* sender')
        line = line.rstrip()
        if line.lstrip().startswith('void MainScene::') and out:
            out.append('')
        out.append(line)
    return out


def format_decl(line):
    return '    ' + line.strip()


def format_member(line):
    line = line.strip()
    if line.endswith(';') and '*' in line:
        line = line[:-1] + ' = nullptr;'
    return '    ' + line


def replace_block(text, marker, new_lines):
    lines = text.splitlines()
    begin_idx = next((i for i, l in enumerate(lines) if f'{marker}_BEGIN' in l), None)
    if begin_idx is None:
        raise ValueError(f"Could not find {marker}_BEGIN marker")
    j = begin_idx + 1
    while j < len(lines) and lines[j].lstrip().startswith('//'):
        j += 1
    end_idx = next((i for i in range(j, len(lines)) if f'{marker}_END' in lines[i]), None)
    if end_idx is None:
        raise ValueError(f"Could not find {marker}_END marker")
    merged = lines[:j] + new_lines + lines[end_idx:]
    return '\n'.join(merged) + '\n'


def main():
    cpp_export_path = HERE / 'LiveEditorCPP.txt'
    hpp_export_path = HERE / 'LiveEditorHPP.txt'
    header_path = HERE / 'MainScene.h'
    cpp_path = HERE / 'MainScene.cpp'

    for p in (cpp_export_path, hpp_export_path, header_path, cpp_path):
        if not p.exists():
            print(f"error: {p} not found", file=sys.stderr)
            return 1

    body_lines, impl_lines = parse_cpp_export(cpp_export_path.read_text(encoding='utf-8'))
    decl_lines, member_lines = parse_hpp_export(hpp_export_path.read_text(encoding='utf-8'))

    new_body = format_body(body_lines)
    new_impls = format_callback_impls(impl_lines)
    new_decls = [format_decl(l) for l in decl_lines]
    new_members = [format_member(l) for l in member_lines]

    header_text = header_path.read_text(encoding='utf-8')
    header_text = replace_block(header_text, 'LIVEEDITOR_CALLBACKS', new_decls)
    header_text = replace_block(header_text, 'LIVEEDITOR_MEMBERS', new_members)
    header_path.write_text(header_text, encoding='utf-8')

    cpp_text = cpp_path.read_text(encoding='utf-8')
    cpp_text = replace_block(cpp_text, 'LIVEEDITOR_INIT', new_body)
    cpp_text = replace_block(cpp_text, 'LIVEEDITOR_CALLBACK_IMPLS', new_impls)
    cpp_path.write_text(cpp_text, encoding='utf-8')

    print(f"Merged {cpp_export_path.name}/{hpp_export_path.name} into {cpp_path.name}/{header_path.name}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
