# 日蚀线 · Eclipse Fleet

[完整成片](https://github.com/cashlee330-ljx/eclipse-fleet/blob/9ac4cc787782c96283b2720d9bcf979b4539697c/media/eclipse-46s.mp4) · [发布包](https://github.com/cashlee330-ljx/eclipse-fleet/blob/9ac4cc787782c96283b2720d9bcf979b4539697c/media/eclipse-publishing.zip) · [制作工程](https://github.com/cashlee330-ljx/eclipse-fleet/blob/9ac4cc787782c96283b2720d9bcf979b4539697c/media/eclipse-production.zip) · [全部素材](https://github.com/cashlee330-ljx/eclipse-fleet/tree/media/media) · [版本说明](https://github.com/cashlee330-ljx/eclipse-fleet/releases/tag/v1.0.0)

如果人类的科技发展没有被锁死，两翼包抄能否突破对手的正面火力？

这部 46 秒的科幻短片用同一套三维模型讲述战局。前 25 秒展示航线推演、舰体装配和舰队编排，后 21 秒将镜头带入交火现场。画面由 C++ 程序在 CPU 上逐帧渲染，字幕排版、配乐和音效由 Python 完成。

[![日蚀线镜头预览，含舰体建模、舰队阵列及交战画面](docs/storyboard.jpg)](docs/storyboard.jpg)

**独立创作声明**　作品受刘慈欣小说《三体》中的科技封锁设想启发，采用 AI 辅助制作。舰船设计、战术和结局均为本片虚构。作品与原著及影视改编的权利方无隶属或官方合作关系。

## 模型与音轨

| 文件 | 内容 |
| --- | --- |
| [人类战舰](work/human.glb) | 31,688 个三角面，分段装甲与五台推进器 |
| [对方旗舰](work/alien.glb) | 42,420 个三角面，镜像弧翼与发光核心 |
| [配乐](work/music.wav) · [音效](work/sfx.wav) · [总混音](work/score.wav) | 46 秒，48 kHz，16 位立体声。剪辑时可单用总混音，或将两条分轨对齐到零点 |
| [分镜与发布文案](docs/发布文案与创作说明.md) · [可选口播字幕](docs/可选口播.srt) | 镜头时间表及前 24 秒的解说提示 |
| [横屏封面](docs/日蚀线-横屏封面.png) · [抖音封面](docs/日蚀线-抖音封面.jpg) · [小红书封面](docs/日蚀线-小红书封面.jpg) | 16∶9、9∶16、3∶4 |

两个 GLB 可在 Blender 中选择「文件 → 导入 → glTF 2.0」打开。自发光材质已内嵌，尾焰、激光和爆炸由影片渲染器生成。

## 从源码构建

建议使用 Ubuntu 24.04、Python 3.12、支持 C++17 的 g++ 和带 libx264 的 FFmpeg。以下命令在仓库根目录执行。

```bash
sudo apt-get install g++ ffmpeg imagemagick fontconfig fonts-noto-cjk fonts-dejavu-core python3-venv
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r src/requirements.txt
```

先渲染几个时间点，检查字体、模型与特效。预览图输出到 `work/a*.jpg`。

```bash
bash src/sky.sh
bash src/build.sh
python3 src/overlay.py see 1.42 12.5 17 24 27 41.5
```

运行 `bash src/remake.sh` 可从头生成天空贴图、编译渲染器、输出 1,104 帧并合成声音。成片为 1920 × 1080、24 fps。完整视频、分段视频及封面写入 `deliver/`，中间文件写入 `work/`。该命令会重新导出 GLB，默认复用仓库中的总混音。

## 调整镜头

模型与装甲参数在 [human.h](src/human.h) 和 [alien.h](src/alien.h)，编队和镜头在 [opening.h](src/opening.h) 和 [battle.h](src/battle.h)。只更新模型可运行 `python3 src/export_models.py`，只重建三条音轨可运行 `python3 src/score.py`。更多操作见[项目说明](docs/项目说明.md)。

字体来源和许可证保存在 [src/fonts](src/fonts/) 中，仅适用于相应字体。原著及相关作品的权利归各自权利人所有。
