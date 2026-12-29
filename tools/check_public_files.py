"""Check public worktree files or the entire Git index without printing matched values."""

import argparse
import os
from pathlib import Path
import re
import subprocess


PATTERNS = {
    "用户目录": r"/(?:home|Users)/[^/\s]+|(?:[a-z]:|/mnt/[a-z])[/\\]Users[/\\]",
    "邮箱": r"[\w.+-]+@[\w.-]+\.[a-z]{2,}",
    "设备地址": r"\b(?:[0-9a-f]{2}[:-]){5}[0-9a-f]{2}\b",
    "个人或设备标识": r"(?:学号|姓名|卡号|序列号|\buid|\bssid)\s*[:：=]\s*\w+",
    "疑似凭据": r'''\b(?:password|passwd|token|api[_-]?key|secret|psk)["']?\s*[:=]\s*["']?[\w+/.-]+''',
    "密钥或令牌": r"-----BEGIN [A-Z ]*PRIVATE KEY-----|(?:gh[pousr]_|github_pat_)[\w]{20,}",
}


def git(*args):
    return subprocess.check_output(['git', *args])


def paths(*args):
    return set(os.fsdecode(git('ls-files', '-z', *args)).split('\0')) - {''}


def check(name, content):
    if b'\0' in content:
        print(f'{name}: 二进制文件，请单独审查')
        return False
    try:
        text = content.decode('utf-8')
    except UnicodeDecodeError:
        print(f'{name}: 无法按 UTF-8 审查')
        return False
    passed = True
    for reason, pattern in PATTERNS.items():
        match = re.search(pattern, text, re.I)
        if match:
            line = text.count('\n', 0, match.start()) + 1
            print(f'{name}:{line}: {reason}')
            passed = False
    return passed


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--staged', action='store_true', help='检查整个索引')
    args = parser.parse_args()
    os.chdir(Path(__file__).resolve().parents[1])
    files = paths('--cached')
    ignored = paths('--cached', '--ignored', '--exclude-per-directory=.gitignore')
    if not args.staged:
        files.update(paths('--others', '--exclude-standard'))
    failed = 0
    for name in sorted(files):
        path = Path(name)
        if not args.staged and not path.exists() and not path.is_symlink():
            continue
        if name in ignored or name.lower().endswith(('.log', '.fwpkg', '.pem', '.key')):
            print(f'{name}: 仅限本地的文件')
            failed += 1
            continue
        if not args.staged and (path.is_symlink() or not path.is_file()):
            print(f'{name}: 非常规文件，请单独审查')
            failed += 1
            continue
        content = git('show', ':' + name) if args.staged else path.read_bytes()
        if not check(name, content):
            failed += 1
    print(f'需复核的文件数 {failed}')
    return int(failed > 0)


if __name__ == '__main__':
    raise SystemExit(main())
