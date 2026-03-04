-- Cabinet_Tables.sql
-- 机柜管理数据库表结构
-- 与原项目保持一致的小写表名

-- ============================================
-- 机柜主表
-- ============================================
CREATE TABLE IF NOT EXISTS cabinet_main_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    product_id TEXT UNIQUE NOT NULL,           -- 产品ID (CAB-YYYY-XXXX)
    product_name TEXT NOT NULL,                -- 机柜名称
    author TEXT,                               -- 作者
    image_path TEXT,                           -- 产品图片路径
    company TEXT,                              -- 定制公司
    create_time TEXT,                          -- 创建时间
    cabinet_type TEXT,                         -- 机柜类型
    description TEXT,                          -- 产品描述
    current_version TEXT DEFAULT 'V1.0',       -- 当前版本
    status INTEGER DEFAULT 1                   -- 状态 (0-删除, 1-正常)
);

-- ============================================
-- 产品组成表
-- ============================================
CREATE TABLE IF NOT EXISTS cabinet_composition_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    product_id TEXT NOT NULL,                  -- 关联产品ID
    component_id TEXT,                         -- 配件ID
    component_name TEXT,                       -- 配件名称
    supplier TEXT,                             -- 生产厂家/供应商
    specification TEXT,                        -- 规格型号
    quantity INTEGER DEFAULT 1,                -- 数量
    unit TEXT,                                 -- 单位
    unit_price REAL DEFAULT 0,                 -- 单价
    description TEXT,                          -- 备注
    status INTEGER DEFAULT 1,                  -- 状态
    FOREIGN KEY(product_id) REFERENCES cabinet_main_table(product_id)
);

-- ============================================
-- 应用项目表
-- ============================================
CREATE TABLE IF NOT EXISTS cabinet_project_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    product_id TEXT NOT NULL,                  -- 关联产品ID
    project_id TEXT,                           -- 项目ID
    project_name TEXT,                         -- 项目名称
    project_code TEXT,                         -- 项目编号
    project_description TEXT,                  -- 项目描述
    customer_name TEXT,                        -- 客户名称
    location TEXT,                             -- 项目地点
    remarks TEXT,                              -- 备注
    status INTEGER DEFAULT 1,                  -- 状态
    FOREIGN KEY(product_id) REFERENCES cabinet_main_table(product_id)
);

-- ============================================
-- 产品详情表
-- ============================================
CREATE TABLE IF NOT EXISTS cabinet_detail_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    product_id TEXT UNIQUE NOT NULL,           -- 关联产品ID
    dimensions TEXT,                           -- 尺寸规格
    weight REAL DEFAULT 0,                     -- 重量(kg)
    material TEXT,                             -- 主体材料
    color TEXT,                                -- 颜色
    power_supply TEXT,                         -- 电源规格
    cooling TEXT,                              -- 散热方式
    protection_level TEXT,                     -- 防护等级
    certifications TEXT,                       -- 认证信息
    tech_params TEXT,                          -- 技术参数
    design_features TEXT,                      -- 设计特点
    application TEXT,                          -- 应用场景
    FOREIGN KEY(product_id) REFERENCES cabinet_main_table(product_id)
);

-- ============================================
-- 更改记录表
-- ============================================
CREATE TABLE IF NOT EXISTS cabinet_change_record_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    product_id TEXT NOT NULL,                  -- 关联产品ID
    version TEXT,                              -- 版本号
    change_date TEXT,                          -- 更改日期
    change_content TEXT,                       -- 更改内容
    change_reason TEXT,                        -- 更改原因
    operator TEXT,                             -- 操作人
    remarks TEXT,                              -- 备注
    FOREIGN KEY(product_id) REFERENCES cabinet_main_table(product_id)
);

-- ============================================
-- 索引
-- ============================================
CREATE INDEX IF NOT EXISTS idx_cabinet_productid ON cabinet_main_table(product_id);
CREATE INDEX IF NOT EXISTS idx_cabinet_type ON cabinet_main_table(cabinet_type);
CREATE INDEX IF NOT EXISTS idx_cabinet_company ON cabinet_main_table(company);
CREATE INDEX IF NOT EXISTS idx_composition_productid ON cabinet_composition_table(product_id);
CREATE INDEX IF NOT EXISTS idx_project_productid ON cabinet_project_table(product_id);
CREATE INDEX IF NOT EXISTS idx_detail_productid ON cabinet_detail_table(product_id);

-- ============================================
-- 示例数据
-- ============================================
INSERT OR IGNORE INTO cabinet_main_table 
(product_id, product_name, author, company, create_time, cabinet_type, description, status)
VALUES 
('CAB-2024-0001', '网络交换机柜', '张工', '深圳科技公司', '2024-01-15 10:30:00', '网络机柜', '用于放置网络交换机和路由器设备', 1),
('CAB-2024-0002', '服务器存储柜', '李工', '北京设备公司', '2024-02-20 14:00:00', '服务器机柜', '42U标准服务器机柜，适合数据中心使用', 1),
('CAB-2024-0003', '工业控制柜', '王工', '上海自动化公司', '2024-03-10 09:15:00', '工业机柜', '用于工业自动化控制系统', 1);

-- 示例产品组成
INSERT OR IGNORE INTO cabinet_composition_table 
(product_id, component_id, component_name, supplier, specification, quantity, unit, unit_price, status)
VALUES 
('CAB-2024-0001', 'COMP-001', '机柜框架', '金属加工厂', '600x800x2000mm', 1, '套', 1500.00, 1),
('CAB-2024-0001', 'COMP-002', '散热风扇', '散热科技', '120mm 12V', 4, '个', 50.00, 1),
('CAB-2024-0002', 'COMP-003', '服务器托盘', '配件工厂', '19英寸标准', 10, '个', 80.00, 1);

-- 示例应用项目
INSERT OR IGNORE INTO cabinet_project_table 
(product_id, project_id, project_name, project_code, customer_name, location, project_description, status)
VALUES 
('CAB-2024-0001', 'PROJ-001', '某银行数据中心项目', 'PROJ-2024-001', '某商业银行', '北京', '银行数据中心网络设备机房建设', 1),
('CAB-2024-0002', 'PROJ-002', '某企业云平台项目', 'PROJ-2024-002', '某科技企业', '深圳', '企业私有云平台建设', 1);

-- 示例产品详情
INSERT OR IGNORE INTO cabinet_detail_table 
(product_id, dimensions, weight, material, color, power_supply, cooling, protection_level, certifications, tech_params, design_features, application)
VALUES 
('CAB-2024-0001', '600x800x2000mm', 85.5, '冷轧钢板', '黑色', 'AC 220V', '强制风冷', 'IP54', 'CE/CCC', '承重能力: 800kg, 散热功率: 500W', '模块化设计，便于扩展; 前后门带透气孔', '数据中心、机房、网络中心'),
('CAB-2024-0002', '600x1000x2200mm', 120.0, '冷轧钢板', '灰色', 'AC 220V', '水冷+风冷', 'IP65', 'CE/CCC/UL', '承重能力: 1200kg, 散热功率: 2000W', '高密度设计，支持热插拔; 智能温控系统', '大型数据中心、云计算中心');
