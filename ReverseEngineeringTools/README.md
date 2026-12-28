# 逆向工具集（ReverseEngineeringTools）

本目录收录纪念碑谷 / 割绳子复刻项目使用的全部逆向工程工具。**所有二进制打包为 zip 走 Git LFS**，仓库 clone 后按需解压使用，不要把解压后的目录提交回仓库（已在 `.gitignore` 中排除）。

## 目录结构

| 文件 | 平台 | 版本 | 说明 |
|---|---|---|---|
| `AssetRipper-2.1.0-win-x64.zip` | Windows x64 | 2.1.0 | Unity 资源提取（贴图/材质/场景） |
| `AssetRipper-2.1.0-mac-arm64.zip` | macOS Apple Silicon | 2.1.0 | 同上 |
| `AssetRipper-2.1.0-mac-x64.zip` | macOS Intel | 2.1.0 | 同上 |
| `Cpp2IL-2022.0.7-win+macos.zip` | Windows + macOS | 2022.0.7 | IL2CPP → C# 反编译（含 macOS ELF 二进制） |
| `dnSpy-6.6.0-win-x64.zip` | Windows x64 | 6.6.0 (dnSpyEx) | .NET IL 反编译/调试 |
| `Il2CppDumper-6.7.46-win.zip` | Windows | v6.7.46 | IL2CPP 元数据导出（生成 dummy DLL / IDA 脚本） |
| `ImageMagick-7.1.2-37-portable-Q16-HDRI-win-x64.zip` | Windows x64 | 7.1.2-37 | 图像批处理（贴图转换 / 尺寸调整） |
| `ImageMagick-7.1.2-39-portable-Q16-HDRI-mac-arm64.zip` | macOS Apple Silicon | 7.1.2-39 | 同上 |
| `vgmstream-r2168-win64.zip` | Windows x64 | r2168 | 游戏音频提取（OGG/WAV 解码） |
| `vgmstream-r2168-mac.zip` | macOS | r2168 | 同上 |
| `ghidra-12.2-public.zip` | 跨平台 (JDK) | 12.2 PUBLIC | 原生反编译（IL2CPP.so 分析），体积 ~1GB |

## 使用方式

```bash
# 1. 确保 git-lfs 已安装并初始化
git lfs install

# 2. clone / pull 后，LFS 会自动下载 zip（首次较慢）
git lfs pull

# 3. 按需解压某个工具
unzip ReverseEngineeringTools/AssetRipper-2.1.0-mac-arm64.zip -d ReverseEngineeringTools/
# 或 Windows:
# Expand-Archive ReverseEngineeringTools\AssetRipper-2.1.0-win-x64.zip -DestinationPath ReverseEngineeringTools\
```

## 注意事项

- **macOS Gatekeeper**：首次运行从网络下载的二进制会被拦截，需在「系统设置 → 隐私与安全性」中手动允许，或执行 `xattr -dr com.apple.quarantine <解压目录>`。
- **Ghidra** 需要本机预装 JDK 21+，`ghidra_12.2_PUBLIC/support/ghidraRun` 启动。
- **解压目录**已被 `.gitignore` 排除，不会误提交；若需新增工具，把 zip 放入本目录即可，`.gitattributes` 已配置自动走 LFS。
- **dnSpy** 仅 Windows 可用（WPF），macOS 下用 AssetRipper + Cpp2IL 替代其功能。
