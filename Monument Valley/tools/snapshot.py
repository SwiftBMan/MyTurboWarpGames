"""[已退役] 修改前的整目录快照。

⚠️ 本脚本自 2026-12 起停用。
原因：版本管理已完全交给 Git（每完成一个主题即提交，跑偏用 git 回滚），
     不再需要文件级整目录快照（Monument Valley/backups/ 已删除）。

保留此文件仅为：
  1. 让历史命令（文档/记忆里残留的 `snapshot.py`）不再报"文件不存在"；
  2. 明确打印退役原因，引导改用 Git 工作流。

如需回滚到旧状态，改用：
  git log --oneline            # 找到目标提交
  git checkout <hash> -- <path>   # 或整分支回滚
"""
import sys


def main():
    print(
        "[snapshot] 本脚本已退役。版本管理由 Git 接管，无需文件级快照。\n"
        "  回滚请用 git：\n"
        "    git log --oneline\n"
        "    git checkout <commit> -- Monument Valley/\n"
        "  详见 AGENTS.md「及时提交」。"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
