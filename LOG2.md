# README - p3

p3 基于 V1 的 v0.4.1。

## DONE

将 entity 重命名为 object

将 nonplayer 重命名为 entity

将窗口标题修改为“P2”

将分辨率改为 320x240

在 json2dat.py 脚本中添加帮助文本（仅添加部分）

将 animation 重命名为 sprite

尝试使用创建全屏窗口的选项（失败）

尝试添加修改分辨率的选项（失败）

去掉了退出时打印的“SDL Quit...”语句

在 object 类中添加 clamp 功能（已经在 player 中实现 inline 函数）

暂时解除了 player 的 clamp

暂时在 main 函数中添加了打印屏幕分辨率的语句

在 app 结构体中添加了窗口标题、窗口属性和按键映射

将创建 SDL_window 时的参数来源改为了 app 结构体

在 app 的默认 Create 函数中硬编码了创建 app 时的默认参数

将 main 函数中的按键映射来源从 SDL_Scancode 改为了 app 结构体

添加了 APP_CreateByFile 函数

改进了 json2dat.py 脚本的语法

json2dat.py 脚本现在可以生成文件而不是打印字符串

json2dat.py 脚本生成 .txt 文件

在 APP_CreateByFile 函数中实现了在初始化时进行游戏设置的功能

在 app 的初始化中加入了缩放比例的计算

在 APP_blit 函数中加入缩放比例

在 Object 中添加了检测 object 是否位于窗口中的函数 OBJECT_isInWindow

在子弹飞出屏幕的检测中使用了全局变量 app 和 OBJECT_isInWindow

添加了用于获取 app 的 WindowDisplayMode 的函数 APP_getWindowDisplayMode

为子弹飞出屏幕的检测专门写了一个静态函数（解决了使用全局变量和需要创建 Object 对象的问题）

使用 APP_getWindowDisplayMode 替换了 clamp 中的硬编码

重新启用了 player 的 clamp 

将 hint 的缩放模式改为了 nearest 以用于像素游戏

通过修改 blit 函数解决了游戏缩放的问题

为 clamp 添加了矩形参数以灵活修改限制范围

将 player 的 clamp 改回硬编码（因为修改 blit 后逻辑上的坐标空间是不发生变化的）

删除了 OBJECT_isInWindow

将 bullet 的 isInWindow 修改为不使用 APP_getWindowDisplayMode 的函数

bullet 的 isInWindow 现在使用硬编码

在 player_object 的 CreateByFile 中添加了设置自机 speed 和 radius 的实现

在 app 中添加了 scale 和 offset 用于实现全屏后的 object-fit:contain 效果

在 app 中实现了 scale 和 offset 的自动计算 

通过 blit 函数实现了全屏后的 object-fit:contain 效果

删除了函数 APP_getWindowDisplayMode

改用 SDL_GetWindowSize 获取窗口分辨率

在 app 的 init 中添加了打印 app 的 scale 和 offset 的语句

导入了 TTF 库并补全了初始化和清理用的代码

在 player 的 clamp 中使用了硬编码的 radius

在 app 中添加了用于导入字体的函数 APP_loadFont

使用 TTF_RenderUTF8_Solid_Wrapped 成功显示了多行 UTF8 文本

新建了 text.c 和 text.h 文件

新建了单例对象 TextManager 用于管理全局的字体

添加了用于 TextManager 的创建和销毁的 TEXT_CreateByFile 和 TEXT_Destroy 函数

添加了用于将文本绘制到屏幕上的 TEXT_blit 函数

为 Reader 添加了缓冲区和相关的 getline 以及 ungetline 函数

在 App 中添加了帧计时器 app.time

在 Sprite 中实现了循环动画和非循环动画

实现了字体管理器 FontManager 和文本行 Textline

为 Textline 添加了立即显示效果和打字机效果

在 main 函数中添加了 setlocale

在 Textline 中实现了 UTF-8 字符的读取（使用 wchar_t）

在 Textline 的 TEXT_blit 中添加了修改 SDL_Surface 的接口和修改文本对齐属性的接口

在 APP_blit 中添加了修改纹理目标矩形的接口

在 Textline 中实现了左对齐、右对齐和居中对齐

添加了 AudioSound 用于管理效果音的播放

添加了 AudioMusic 用于管理背景音乐的播放

## TODO

在 PlayerObject 中添加动画，动画对象是 Anime ，在 Sprite 中实现？？

Sprite 中，需要实现通过单个图像文件加载动画帧的函数

将对象注册到状态机中，这是 Stage 系统需要做的事情。说是“注册”，实际上就是向游戏的主循环中添加 Update 函数。这个函数的参数是对象的状态转移所必须的参数。
Stage 是所有游戏对象的总管理者，它在 main 函数中的 Update 负责所有游戏对象的更新。
理论上来说，每种游戏都可以对应一个 Stage ，我可以实现 STG 的 Stage ，也可以实现 AVG 的 Stage

研究如何播放音频

音频与动画都不是瞬间的行为，它们都需要持续一段时间

它们都需要用到时序信号进行控制，外部的时序信号会影响其内部的计数器（本质上是一个状态变量）。它们的每个实例都要维护自己的状态数据。

它们的结构体中包含了一个实例运行期间的状态数据。初始化状态由脚本决定。更新方式由其内部逻辑与外部的控制信号决定。

Stage 中需要包含一个游戏中的全部数据。

脚本系统：应该在 app 中包含一个帧计时器，这样，它就可以作为某些函数的时序触发信号

文本显示系统应该是类似 player_object 那样的模式，创建实体后会需要注册一个持续更新的函数（Update），在循环中监听事件并执行相应的操作。

需要一个 TextManager 作为单例，管理多个 TextBox 。对 TextBox 进行管理的模式类似于未来的 EntityManager 。那个我也没写好。怪不得这个也写不好。

研究如何读取手柄输入

学习使用 SDL_RenderCopyEx 函数实现纹理的旋转
