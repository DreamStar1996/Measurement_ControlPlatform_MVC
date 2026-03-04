#ifndef ELADEF_H
#define ELADEF_H

#include <QObject>
#include <QFlags>

#define ElaDefVersion "1.0.0"

#ifndef ELA_EXPORT
#define ELA_EXPORT
#endif

// 主题类型
namespace ElaThemeType {
    enum ThemeMode {
        Light = 0,
        Dark = 1
    };
    
    enum ThemeColor {
        ScrollBarHandle,
        WindowBase,
        WindowCentralStackBase,
        PrimaryNormal,
        PrimaryHover,
        PrimaryPress,
        PopupBorder,
        PopupBorderHover,
        PopupBase,
        PopupHover,
        DialogBase,
        DialogLayoutArea,
        BasicText,
        BasicTextInvert,
        BasicDetailsText,
        BasicTextNoFocus,
        BasicTextDisable,
        BasicTextPress,
        BasicBorder,
        BasicBorderDeep,
        BasicBorderHover,
        BasicBase,
        BasicBaseDeep,
        BasicDisable,
        BasicHover,
        BasicPress,
        BasicSelectedHover,
        BasicBaseLine,
        BasicHemline,
        BasicIndicator,
        BasicChute,
        BasicAlternating,
        BasicBaseAlpha,
        BasicBaseDeepAlpha,
        BasicHoverAlpha,
        BasicPressAlpha,
        BasicSelectedAlpha,
        BasicSelectedHoverAlpha,
        StatusDanger,
        ToggleSwitchNoToggledCenter
    };
}

// 导航类型
namespace ElaNavigationType {
    enum NodeOperateReturnType {
        Success = 0,
        TargetNodeInvalid,
        TargetNodeTypeError,
        TargetNodeDepthLimit,
        PageInvalid,
        FooterUpperLimit
    };
    
    enum NavigationDisplayMode {
        Auto = 0,
        Minimal,
        Compact,
        Maximal
    };
    
    enum NavigationNodeType {
        PageNode = 0,
        FooterNode
    };
}

// 应用栏类型
namespace ElaAppBarType {
    enum ButtonType {
        MinimizeButtonHint = 0x01,
        MaximizeButtonHint = 0x02,
        CloseButtonHint = 0x04,
        StayTopButtonHint = 0x08,
        ThemeChangeButtonHint = 0x10
    };
    Q_DECLARE_FLAGS(ButtonFlags, ButtonType)
}

// ElaAwesome 图标类型 - 使用真实字体代码
namespace ElaIconType {
    enum IconName {
        None = 0x0,
        
        // 常用图标
        Home = 0xE80F,
        HomeFill = 0xE80E,
        Search = 0xE721,
        Settings = 0xE713,
        SettingsFill = 0xE712,
        User = 0xE77B,
        UserFill = 0xE77A,
        
        // 文件与文件夹
        Folder = 0xE8B7,
        FolderFill = 0xE8D5,
        FolderOpen = 0xE838,
        File = 0xE7C3,
        FileFill = 0xE729,
        Document = 0xE8A5,
        DocumentFill = 0xE8A4,
        
        // 编辑操作
        Edit = 0xE70F,
        Delete = 0xE74D,
        Add = 0xE710,
        Remove = 0xE738,
        Copy = 0xE8C8,
        Paste = 0xE77F,
        Cut = 0xE8C6,
        Save = 0xE74E,
        
        // 选中与确认
        Check = 0xE73E,
        CheckCircle = 0xE73A,
        Close = 0xE711,
        Cancel = 0xE711,
        
        // 导航箭头
        Menu = 0xE700,
        ArrowLeft = 0xE72B,
        ArrowRight = 0xE72A,
        ArrowUp = 0xE70E,
        ArrowDown = 0xE70D,
        ChevronLeft = 0xE76B,
        ChevronRight = 0xE76C,
        ChevronUp = 0xE70E,
        ChevronDown = 0xE70D,
        Back = 0xE72B,
        Forward = 0xE72A,
        
        // 日夜模式
        Sun = 0xE706,
        Moon = 0xE708,
        
        // 收藏与标记
        Star = 0xE734,
        StarFill = 0xE735,
        Heart = 0xEB51,
        HeartFill = 0xEB52,
        Flag = 0xE7C1,
        Pin = 0xE718,
        Bookmark = 0xE8A4,
        Tag = 0xE8EC,
        
        // 通知与消息
        Bell = 0xEA8F,
        Mail = 0xE715,
        Message = 0xE8BD,
        Comment = 0xE90A,
        Chat = 0xE8BD,
        
        // 时间日历
        Calendar = 0xE787,
        Clock = 0xE823,
        Timer = 0xE916,
        Alarm = 0xE910,
        
        // 安全与锁定
        Lock = 0xE72E,
        Unlock = 0xE785,
        Shield = 0xE83D,
        Key = 0xE8D7,
        
        // 可见性
        Eye = 0xE7B3,
        EyeOff = 0xED1A,
        
        // 传输操作
        Download = 0xE896,
        Upload = 0xE898,
        Sync = 0xE895,
        Refresh = 0xE72C,
        
        // 筛选排序
        Filter = 0xE71C,
        Sort = 0xE8CB,
        
        // 列表与布局
        List = 0xEA37,
        Grid = 0xE80A,
        Table = 0xE80A,
        Layout = 0xE8A1,
        
        // 图表与数据
        Chart = 0xE9D9,
        ChartLine = 0xE9D2,
        ChartBar = 0xE9D5,
        ChartPie = 0xEB05,
        Analytics = 0xE9D9,
        
        // 数据存储
        Database = 0xEE94,
        Server = 0xE839,
        Cloud = 0xE753,
        Storage = 0xE7F1,
        
        // 开发工具
        Code = 0xE943,
        Terminal = 0xE756,
        Bug = 0xEBE8,
        
        // 工具
        Tool = 0xE90F,
        Wrench = 0xE90F,
        Hammer = 0xE90F,
        Gear = 0xE713,
        Sliders = 0xE9E9,
        
        // 链接
        Link = 0xE71B,
        Unlink = 0xE8A7,
        Share = 0xE72D,
        
        // 媒体控制
        Play = 0xE768,
        Pause = 0xE769,
        Stop = 0xE71A,
        Previous = 0xE892,
        Next = 0xE893,
        
        // 缩放与窗口
        ZoomIn = 0xE8A3,
        ZoomOut = 0xE71F,
        Fullscreen = 0xE740,
        Minimize = 0xE921,
        Maximize = 0xE922,
        Window = 0xE737,
        WindowMinimize = 0xE949,
        WindowMaximize = 0xE739,
        WindowRestore = 0xE923,
        Xmark = 0xE711,
        
        // 图层
        Layer = 0xE81E,
        Stack = 0xE7F7,
        
        // 容器
        Box = 0xE7F1,
        Package = 0xE7B8,
        Archive = 0xE7B8,
        Cube = 0xE7F1,
        
        // 回收站
        Trash = 0xE74D,
        Recycle = 0xE894,
        
        // 媒体文件
        Image = 0xE8B9,
        Photo = 0xE722,
        Video = 0xE8B2,
        Audio = 0xE8D6,
        Music = 0xE8D6,
        
        // 书籍与文档
        Book = 0xE82D,
        Library = 0xE8F1,
        
        // 位置
        Location = 0xE81D,
        Map = 0xE826,
        Globe = 0xE774,
        Compass = 0xE81D,
        
        // 通信
        Phone = 0xE717,
        Call = 0xE717,
        
        // 信息提示
        Info = 0xE946,
        Help = 0xE897,
        Question = 0xE897,
        Warning = 0xE7BA,
        Error = 0xE783,
        Success = 0xE73E,
        
        // 电源与硬件
        Power = 0xE7E8,
        Battery = 0xE850,
        Cpu = 0xE950,
        Memory = 0xE964,
        Disk = 0xEDA2,
        
        // 网络
        Network = 0xE968,
        Wifi = 0xE701,
        Bluetooth = 0xE702,
        Signal = 0xE871,
        
        // 打印与导出
        Print = 0xE749,
        Export = 0xEDE1,
        Import = 0xE8B5,
        
        // 撤销重做
        Undo = 0xE7A7,
        Redo = 0xE7A6,
        History = 0xE81C,
        
        // 用户与权限
        People = 0xE716,
        Group = 0xE902,
        Admin = 0xE7EE,
        
        // 应用与扩展
        Apps = 0xE74C,
        Extension = 0xE74C,
        Plugin = 0xE74C,
        
        // 面板与侧边栏
        Sidebar = 0xE89F,
        Panel = 0xE8A1,
        Dashboard = 0xF246,
        
        // 其他常用
        More = 0xE712,
        MoreVertical = 0xE10C,
        Options = 0xE10C,
        Ellipsis = 0xE10C,
        
        // 附件
        Attach = 0xE723,
        Clip = 0xE723
    };
}

#endif // ELADEF_H
