# TRUCK

这是一个 C 语言项目，已配置好 **raylib 6.2** 和 **raygui 5.0**，可以直接在 `.c` 文件中使用这两个库。

当前工程包含一个可运行的最小示例 `TRUCK/main.c`；开始写自己的程序时，替换它即可。

## 版本与来源

| 库 | 版本 | 说明 |
| --- | --- | --- |
| raylib | 6.2 | 官方 Windows MSVC 预编译静态库（x64 / Win32） |
| raygui | 5.0 | 单头文件库，来自官方 5.0 标签的 `src/raygui.h` |

官方发布页：

- raylib: <https://github.com/raysan5/raylib/releases/tag/6.2>
- raygui: <https://github.com/raysan5/raygui/tree/5.0>

两者的许可证均为 zlib，已分别保留在 `third_party/raylib/LICENSE` 和 `third_party/raygui/LICENSE`。

## 目录结构

```text
TRUCK/
├─ main.c                              # 最小示例，可替换成自己的 main
├─ raygui.c                            # raygui 的唯一实现文件
├─ third_party/
│  ├─ raylib/
│  │  ├─ include/                      # raylib.h、raymath.h、rlgl.h
│  │  └─ lib/
│  │     ├─ x64/raylib.lib
│  │     └─ Win32/raylib.lib
│  └─ raygui/
│     └─ include/raygui.h
├─ TRUCK.vcxproj
└─ TRUCK.vcxproj.filters
```

项目使用的是 raylib **静态库**，运行时不依赖额外的 `raylib.dll`。

## 在 .c 文件中使用

新建一个源文件（.c）后，直接包含头文件即可：

```c
#include "raylib.h"
#include "raygui.h"

int main(void)
{
    bool checked = false;

    InitWindow(800, 600, "TRUCK");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        GuiCheckBox((Rectangle){ 40, 40, 24, 24 }, "raygui works", &checked);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
```

不需要再手动修改包含目录或附加依赖项。

### 重要：不要重复定义 raygui 实现

`TRUCK/raygui.c` 已经包含下面这段代码：

```c
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
```

raygui 是单头文件库，`RAYGUI_IMPLEMENTATION` **只能在一个编译单元里定义一次**。因此：

- 其他 `.c` 文件只写 `#include "raygui.h"` 即可；
- 不要在其他 `.c` 文件里再次定义 `RAYGUI_IMPLEMENTATION`，否则会出现重复定义链接错误。

## Visual Studio 配置内容

以下设置已应用到 `Debug|Win32`、`Release|Win32`、`Debug|x64`、`Release|x64` 四个配置：

| 设置 | 值 |
| --- | --- |
| C 语言标准 | C11（`stdc11`，只影响 `.c`；`.cpp` 仍为 C++20） |
| 附加包含目录 | `third_party\raylib\include`；`third_party\raygui\include` |
| 附加库目录 | `third_party\raylib\lib\$(Platform)` |
| 附加依赖项 | `raylib.lib; winmm.lib; gdi32.lib; user32.lib; shell32.lib` |
| 子系统 | 控制台（Console），因此可以直接使用 `int main(void)` |

工程平台名和库目录的对应关系：

- `x64` → `third_party\raylib\lib\x64\raylib.lib`
- `Win32` → `third_party\raylib\lib\Win32\raylib.lib`

> 解决方案 `.slnx` 中的平台名是 `x64` 和 `x86`；其中 `x86` 对应工程里的 `Win32`。  
> 如使用命令行，要构建 x86：`msbuild TRUCK.slnx /p:Configuration=Debug /p:Platform=x86`。  
> 构建 x64：`msbuild TRUCK.slnx /p:Configuration=Debug /p:Platform=x64`。

## 添加自己的源文件

1. 在 Visual Studio 中右键 `TRUCK` 项目 → **添加** → **新建项** → 选择 **C++ 文件 (.cpp)**，将文件名改为以 `.c` 结尾（例如 `game.c`）。
2. 写入 `#include "raylib.h"` 和 `#include "raygui.h"`。
3. 整个工程只保留一个 `main` 函数。开始写自己的程序时，可以替换现有的 `main.c`。

## 关于构建警告

使用官方预编译 raylib 静态库时，Debug 配置可能出现：

- `LNK4098`：预编译的 `raylib.lib` 使用 Release CRT（`/MD`），而 Debug 工程使用 Debug CRT（`/MDd`）；
- `LNK4099`：官方压缩包没有附带 `raylib.pdb`。

这两个都是链接警告，不影响编译、链接和运行。如果希望完全消除，可以改为从源码用相同的运行时库自行编译 raylib。

## 字体提示

raylib/raygui 的默认字体只包含 ASCII 字符。如果界面中要显示中文，需要自行准备包含中文字形的字体，并通过 `LoadFontEx()` / `GuiSetFont()` 设置。
