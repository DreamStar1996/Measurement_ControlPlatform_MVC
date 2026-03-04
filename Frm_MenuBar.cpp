#include "Frm_MenuBar.h"
#include <QVBoxLayout>

Frm_MenuBar::Frm_MenuBar(QWidget *parent) : QWidget(parent) {
    setupUI();
    initMenu();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Frm_MenuBar::themeChanged);
}

Frm_MenuBar::~Frm_MenuBar() {}

void Frm_MenuBar::setupUI() {
    setFixedWidth(260);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    
    m_navBar = new ElaNavigationBar(this);
    m_navBar->setNavigationBarWidth(260);
    m_navBar->setUserInfoCardVisible(true);
    m_navBar->setUserInfoCardTitle("测控平台");
    m_navBar->setUserInfoCardSubTitle("庆安航空电子有限公司");
    layout->addWidget(m_navBar);
    
    connect(m_navBar, &ElaNavigationBar::navigationNodeClicked, this, &Frm_MenuBar::onNavigationNodeClicked);
}

void Frm_MenuBar::initMenu() {
    QString key;
    
    // 一级菜单
    m_navBar->addPageNode("首页", nullptr, ElaIconType::Home);
    m_navBar->addPageNode("项目清单", nullptr, ElaIconType::List);
    m_navBar->addPageNode("问题清单", nullptr, ElaIconType::Warning);
    
    // 总体组成
    QString compositionKey;
    m_navBar->addExpanderNode("总体组成", compositionKey, ElaIconType::Box);
    m_navBar->addPageNode("机柜", nullptr, compositionKey, ElaIconType::Server);
    m_navBar->addPageNode("便携式工控机", nullptr, compositionKey, ElaIconType::Terminal);
    m_navBar->addPageNode("总体-便携式一体机", nullptr, compositionKey, ElaIconType::Package);
    
    // 工作原理
    QString principleKey;
    m_navBar->addExpanderNode("工作原理", principleKey, ElaIconType::Chart);
    m_navBar->addPageNode("上位机+下位机", nullptr, principleKey, ElaIconType::Network);
    m_navBar->addPageNode("工控机", nullptr, principleKey, ElaIconType::Cpu);
    m_navBar->addPageNode("原理-便携式一体机", nullptr, principleKey, ElaIconType::Memory);
    m_navBar->addPageNode("上位机+调理箱", nullptr, principleKey, ElaIconType::Disk);
    
    // 硬件设计
    QString hardwareKey;
    m_navBar->addExpanderNode("硬件设计", hardwareKey, ElaIconType::Cpu);
    
    QString controllerHwKey;
    m_navBar->addExpanderNode("控制器硬件设计", controllerHwKey, hardwareKey, ElaIconType::Gear);
    m_navBar->addPageNode("定制单板-信号检测", nullptr, controllerHwKey, ElaIconType::Signal);
    m_navBar->addPageNode("机箱设计", nullptr, controllerHwKey, ElaIconType::Box);
    
    QString hydraulicKey;
    m_navBar->addExpanderNode("定制单板-液压", hydraulicKey, controllerHwKey, ElaIconType::Tool);
    m_navBar->addPageNode("主控板", nullptr, hydraulicKey, ElaIconType::Cpu);
    m_navBar->addPageNode("驱动模块", nullptr, hydraulicKey, ElaIconType::Gear);
    m_navBar->addPageNode("高速采集板(50KSPS)", nullptr, hydraulicKey, ElaIconType::Signal);
    m_navBar->addPageNode("激磁解调板", nullptr, hydraulicKey, ElaIconType::Sliders);
    m_navBar->addPageNode("压力传感器激励/解调", nullptr, hydraulicKey, ElaIconType::Sliders);
    m_navBar->addPageNode("接近传感器激励/解调", nullptr, hydraulicKey, ElaIconType::Sliders);
    m_navBar->addPageNode("其他传感器激励/解调", nullptr, hydraulicKey, ElaIconType::Sliders);
    
    m_navBar->addPageNode("上位机硬件设计", nullptr, hardwareKey, ElaIconType::Terminal);
    
    // 软件设计
    QString softwareKey;
    m_navBar->addExpanderNode("软件设计", softwareKey, ElaIconType::Code);
    m_navBar->addPageNode("表格显示", nullptr, softwareKey, ElaIconType::Table);
    m_navBar->addPageNode("自动测试", nullptr, softwareKey, ElaIconType::Play);
    m_navBar->addPageNode("通信接口配置", nullptr, softwareKey, ElaIconType::Network);
    m_navBar->addPageNode("曲线绘制", nullptr, softwareKey, ElaIconType::Chart);
    m_navBar->addPageNode("数据校准", nullptr, softwareKey, ElaIconType::Sliders);
    m_navBar->addPageNode("数据回读", nullptr, softwareKey, ElaIconType::Download);
    m_navBar->addPageNode("数据存储", nullptr, softwareKey, ElaIconType::Database);
    m_navBar->addPageNode("文档管理", nullptr, softwareKey, ElaIconType::Document);
    m_navBar->addPageNode("动态模拟", nullptr, softwareKey, ElaIconType::Play);
    m_navBar->addPageNode("帮助模块", nullptr, softwareKey, ElaIconType::Help);
    m_navBar->addPageNode("生命周期实现", nullptr, softwareKey, ElaIconType::Clock);
    m_navBar->addPageNode("换行功能", nullptr, softwareKey, ElaIconType::Edit);
    m_navBar->addPageNode("模态切换", nullptr, softwareKey, ElaIconType::Window);
    m_navBar->addPageNode("总体设计", nullptr, softwareKey, ElaIconType::Layout);
    m_navBar->addPageNode("参数配置", nullptr, softwareKey, ElaIconType::Settings);
    m_navBar->addPageNode("电源控制", nullptr, softwareKey, ElaIconType::Power);
    m_navBar->addPageNode("自检", nullptr, softwareKey, ElaIconType::Check);
    m_navBar->addPageNode("状态监测", nullptr, softwareKey, ElaIconType::Eye);
    m_navBar->addPageNode("用户认证", nullptr, softwareKey, ElaIconType::Lock);
    m_navBar->addPageNode("用户管理", nullptr, softwareKey, ElaIconType::User);
    
    // 专用方案集
    QString solutionsKey;
    m_navBar->addExpanderNode("专用方案集", solutionsKey, ElaIconType::Folder);
    m_navBar->addPageNode("脉冲采集设备", nullptr, solutionsKey, ElaIconType::Signal);
    m_navBar->addPageNode("挂锁提升", nullptr, solutionsKey, ElaIconType::Lock);
    m_navBar->addPageNode("机舱模拟器", nullptr, solutionsKey, ElaIconType::Globe);
    m_navBar->addPageNode("襟翼控制装置试验台", nullptr, solutionsKey, ElaIconType::Tool);
    m_navBar->addPageNode("舱门控制器测试设备", nullptr, solutionsKey, ElaIconType::Tool);
    m_navBar->addPageNode("襟翼控制器", nullptr, solutionsKey, ElaIconType::Gear);
    m_navBar->addPageNode("舱门作动机构", nullptr, solutionsKey, ElaIconType::Gear);
    m_navBar->addPageNode("舱门作动筒", nullptr, solutionsKey, ElaIconType::Gear);
    m_navBar->addPageNode("液压通用试验台", nullptr, solutionsKey, ElaIconType::Tool);
    m_navBar->addPageNode("通用防雷设备", nullptr, solutionsKey, ElaIconType::Shield);
    m_navBar->addPageNode("导弹发射装置", nullptr, solutionsKey, ElaIconType::Gear);
    m_navBar->addPageNode("信号采集设备", nullptr, solutionsKey, ElaIconType::Signal);
    m_navBar->addPageNode("挂锁驱动控制试验台", nullptr, solutionsKey, ElaIconType::Tool);
    m_navBar->addPageNode("印刷板组件试验台", nullptr, solutionsKey, ElaIconType::Layer);
    m_navBar->addPageNode("多挂点诱饵弹模拟器", nullptr, solutionsKey, ElaIconType::Globe);
    m_navBar->addPageNode("前轮转弯", nullptr, solutionsKey, ElaIconType::Gear);
    m_navBar->addPageNode("激励器", nullptr, solutionsKey, ElaIconType::Signal);
    m_navBar->addPageNode("灭火控制器试验台", nullptr, solutionsKey, ElaIconType::Tool);
    m_navBar->addPageNode("高升力地面维护器", nullptr, solutionsKey, ElaIconType::Tool);
    
    // 板卡资料
    QString boardsKey;
    m_navBar->addExpanderNode("板卡资料", boardsKey, ElaIconType::Layer);
    m_navBar->addPageNode("极光电子", nullptr, boardsKey, ElaIconType::Cpu);
    m_navBar->addPageNode("凯瑞测控", nullptr, boardsKey, ElaIconType::Cpu);
    
    // 其他功能
    QString toolsKey;
    m_navBar->addExpanderNode("其他功能", toolsKey, ElaIconType::Tool);
    m_navBar->addPageNode("数据库全查询", nullptr, toolsKey, ElaIconType::Database);
    
    // 底部固定项
    QString settingsKey, aboutKey;
    m_navBar->addFooterNode("设置", settingsKey, 0, ElaIconType::Settings);
    m_navBar->addFooterNode("关于", aboutKey, 0, ElaIconType::Info);
}

QWidget* Frm_MenuBar::getPageByKey(const QString &key) const {
    return m_navBar->getPageByKey(key);
}

void Frm_MenuBar::onNavigationNodeClicked(ElaNavigationType::NavigationNodeType nodeType, QString nodeKey, bool isRouteBack) {
    Q_UNUSED(nodeType) Q_UNUSED(isRouteBack)
    QString title = m_navBar->getNodeTitle(nodeKey);
    QWidget* page = m_navBar->getPageByKey(nodeKey);
    emit menuItemClicked(title.isEmpty() ? nodeKey : title, page);
}
