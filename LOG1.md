# LOG

## v0.0.1

最简的游戏引擎，启动窗口，处理输入，绘制精灵。

添加 Entity 类。

添加 Player 类，将 Entity 和 Player 类组合使用可以绘制出一个能够操控、显示精灵图的自机角色。

在 main.c 中展示了最简用法。

## v0.0.2

将 SDLApp 类修改为 App 类。

添加了 Bullet 类。

## v0.1.0

添加了 Shooter 类。

现在可以将 Player、Entity、Shooter 组合使用，使之成为一个可以发射子弹的自机角色。main.c 中展示了基本用法。

修改了包含 SDL 的头文件，现在不会在编辑器里提示错误了。

## v0.2.0

添加了 NonPlayer 类。这个类可以设置一个固定速度，然后在更新时按照这个速度做匀速直线运动。

现在可以组合 NonPlayer、Entity 和 Shooter，使之成为一个可以发射子弹的被动移动角色。main.c 中展示了基本用法。

## v0.2.1

在 Player 中添加了将玩家自机限制在窗口内的功能。

## v0.3.0

添加了 Camera 类。该类包含了一个虚拟摄像机，可以与 Entity 组合进行更新，将其坐标从世界坐标变换到屏幕坐标。通过移动 Camera 的位置，就可以实现卷轴效果。

在 main.c 中添加了使用示例。

因为 Camera 中要用到，在 vector.h 中添加了自减操作。将 vector.h 改为了 static inline 形式，因为它属于经常需要调用的函数。

## v0.4.0

添加了 List （链表）数据结构。

添加了 PlayerEntity 类，可以统一管理 Player、Shooter 和 Entity 这几个需要互相配合的类。

添加了 NonPlayerEntity 类，可以统一管理 NonPlayer、Shooter 和 Entity 这几个需要互相配合的类。

之后预计添加 NonPlayerEntiyGroup 类，为 NonPlayerEntity 预分配一块内存区域，并进行管理。NonPlayerEntity 的创建应该使用 NonPlayerEntiyGroup 的创建函数。

还要添加使用字符串初始化对象的方式。

还要添加专门用于管理动画的 Animation 类。

## v0.4.1

添加了专门用于管理动画的 Animation 类。这是一个简单的定长数组的封装。


