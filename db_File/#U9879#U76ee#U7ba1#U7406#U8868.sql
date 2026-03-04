-- =====================================================
-- 项目清单管理数据库表结构设计 (精简版)
-- 主表: Project_main_table
-- 适用于 Measurement_ControlPlatform_MVC
-- =====================================================

-- =====================================================
-- 1. Project_status_table - 项目状态字典表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_status_table (
    status_id INTEGER PRIMARY KEY AUTOINCREMENT,
    status_name TEXT NOT NULL UNIQUE,
    status_color TEXT DEFAULT '#999999',
    status_icon TEXT DEFAULT 'circle',
    sort_order INTEGER DEFAULT 0,
    is_active INTEGER DEFAULT 1,
    description TEXT,
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 插入默认状态数据
INSERT OR IGNORE INTO Project_status_table (status_name, status_color, status_icon, sort_order, description) VALUES
('未开始', '#9E9E9E', 'circle-gray', 1, '项目尚未启动'),
('进行中', '#4CAF50', 'circle-green', 2, '项目正在执行中'),
('已暂停', '#FF9800', 'circle-orange', 3, '项目暂时搁置'),
('已完成', '#2196F3', 'circle-blue', 4, '项目已顺利完成'),
('已逾期', '#F44336', 'circle-red', 5, '项目超过预定结束日期'),
('已取消', '#795548', 'circle-brown', 6, '项目已取消');

-- =====================================================
-- 2. Project_customer_table - 项目客户表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_customer_table (
    customer_id INTEGER PRIMARY KEY AUTOINCREMENT,
    customer_code TEXT UNIQUE,
    customer_name TEXT NOT NULL,
    customer_short_name TEXT,
    contact_person TEXT,
    contact_phone TEXT,
    contact_email TEXT,
    fax TEXT,
    address TEXT,
    city TEXT,
    province TEXT,
    postal_code TEXT,
    country TEXT DEFAULT '中国',
    industry TEXT,
    company_type TEXT,
    level TEXT DEFAULT '普通',
    credit_rating TEXT DEFAULT 'A',
    total_projects INTEGER DEFAULT 0,
    total_amount REAL DEFAULT 0,
    bank_name TEXT,
    bank_account TEXT,
    tax_number TEXT,
    website TEXT,
    notes TEXT,
    is_active INTEGER DEFAULT 1,
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    update_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    created_by TEXT,
    updated_by TEXT
);

-- 创建客户索引
CREATE INDEX IF NOT EXISTS idx_customer_name ON Project_customer_table(customer_name);
CREATE INDEX IF NOT EXISTS idx_customer_code ON Project_customer_table(customer_code);

-- 插入示例客户数据
INSERT OR IGNORE INTO Project_customer_table (customer_code, customer_name, customer_short_name, contact_person, contact_phone, industry, level) VALUES
('CUST001', '中国航天科技集团', '航天科技', '张工', '010-88888888', '航空航天', 'VIP'),
('CUST002', '中国船舶工业集团', '船舶工业', '李经理', '021-66666666', '船舶制造', 'VIP'),
('CUST003', '中国兵器工业集团', '兵器工业', '王主任', '010-77777777', '国防军工', 'VIP'),
('CUST004', '国家电网公司', '国家电网', '赵工', '010-95598', '电力能源', '重要'),
('CUST005', '中国石油天然气集团', '中石油', '刘经理', '010-59986114', '石油化工', '重要'),
('CUST006', '华为技术有限公司', '华为', '陈工', '0755-28780808', '通信电子', '重要'),
('CUST007', '中国中车集团', '中车集团', '孙经理', '010-51849999', '轨道交通', '重要'),
('CUST008', '比亚迪股份有限公司', '比亚迪', '周工', '0755-89888888', '新能源汽车', '普通');

-- =====================================================
-- 3. Project_category_table - 项目分类表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_category_table (
    category_id INTEGER PRIMARY KEY AUTOINCREMENT,
    category_name TEXT NOT NULL UNIQUE,
    category_code TEXT UNIQUE,
    parent_id INTEGER DEFAULT 0,
    icon TEXT,
    color TEXT DEFAULT '#3498db',
    sort_order INTEGER DEFAULT 0,
    description TEXT,
    is_active INTEGER DEFAULT 1,
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 插入项目分类数据
INSERT OR IGNORE INTO Project_category_table (category_name, category_code, icon, color, sort_order, description) VALUES
('数据采集系统', 'DAQ', 'chart', '#3498db', 1, '数据采集相关项目'),
('测控系统', 'MCS', 'gauge', '#2ecc71', 2, '测量控制系统项目'),
('自动化改造', 'AUTO', 'robot', '#e74c3c', 3, '自动化改造升级项目'),
('软件开发', 'SOFT', 'code', '#9b59b6', 4, '软件开发定制项目'),
('系统集成', 'INTEG', 'link', '#f39c12', 5, '系统集成项目'),
('技术服务', 'SERVICE', 'tools', '#1abc9c', 6, '技术支持服务项目'),
('维护保养', 'MAINT', 'wrench', '#34495e', 7, '设备维护保养项目');

-- =====================================================
-- 4. Project_main_table - 项目主表 (核心表)
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_main_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id TEXT NOT NULL UNIQUE,
    project_name TEXT NOT NULL,
    project_code TEXT,
    project_description TEXT,
    
    -- 客户信息
    customer_id INTEGER,
    customer_name TEXT,
    contact_person TEXT,          -- 项目客户名
    contact_phone TEXT,
    contact_email TEXT,
    
    -- 验收单位
    acceptance_unit TEXT,         -- 验收单位
    
    -- 项目地点
    project_location TEXT,
    province TEXT,
    city TEXT,
    address_detail TEXT,
    
    -- 时间信息
    start_date DATE,
    end_date DATE,
    actual_start_date DATE,
    actual_end_date DATE,
    
    -- 状态与进度
    status TEXT DEFAULT '未开始',
    progress INTEGER DEFAULT 0,
    priority TEXT DEFAULT '普通',
    
    -- 财务信息
    budget REAL DEFAULT 0,
    actual_cost REAL DEFAULT 0,
    contract_amount REAL DEFAULT 0,
    payment_received REAL DEFAULT 0,
    payment_pending REAL DEFAULT 0,
    
    -- 分类与来源
    category_id INTEGER,
    category_name TEXT,
    source_type TEXT,
    source_id TEXT,
    source_name TEXT,
    
    -- 人员信息
    project_manager TEXT,
    project_manager_phone TEXT,
    team_members TEXT,
    
    -- 附加信息
    tags TEXT,
    attachments TEXT,
    remarks TEXT,
    
    -- 同步信息
    is_synced INTEGER DEFAULT 0,
    sync_source TEXT,
    sync_time DATETIME,
    
    -- 系统字段
    version INTEGER DEFAULT 1,
    is_deleted INTEGER DEFAULT 0,
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    update_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    created_by TEXT,
    updated_by TEXT,
    
    -- 外键约束
    FOREIGN KEY (customer_id) REFERENCES Project_customer_table(customer_id),
    FOREIGN KEY (category_id) REFERENCES Project_category_table(category_id)
);

-- 创建项目主表索引
CREATE INDEX IF NOT EXISTS idx_project_id ON Project_main_table(project_id);
CREATE INDEX IF NOT EXISTS idx_project_name ON Project_main_table(project_name);
CREATE INDEX IF NOT EXISTS idx_project_status ON Project_main_table(status);
CREATE INDEX IF NOT EXISTS idx_project_customer ON Project_main_table(customer_id);
CREATE INDEX IF NOT EXISTS idx_project_customer_name ON Project_main_table(customer_name);
CREATE INDEX IF NOT EXISTS idx_project_date ON Project_main_table(start_date, end_date);
CREATE INDEX IF NOT EXISTS idx_project_manager ON Project_main_table(project_manager);
CREATE INDEX IF NOT EXISTS idx_project_priority ON Project_main_table(priority);
CREATE INDEX IF NOT EXISTS idx_project_category ON Project_main_table(category_name);
CREATE INDEX IF NOT EXISTS idx_project_acceptance_unit ON Project_main_table(acceptance_unit);

-- =====================================================
-- 5. Project_timeline_table - 项目流程时间线表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_timeline_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id TEXT NOT NULL,
    step_name TEXT NOT NULL,
    step_order INTEGER DEFAULT 0,
    status TEXT DEFAULT '待开始',
    planned_date DATE,
    actual_date DATE,
    description TEXT,
    operator TEXT,
    remarks TEXT,
    is_milestone INTEGER DEFAULT 0,
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    update_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    
    FOREIGN KEY (project_id) REFERENCES Project_main_table(project_id) ON DELETE CASCADE
);

-- 创建时间线索引
CREATE INDEX IF NOT EXISTS idx_timeline_project ON Project_timeline_table(project_id);
CREATE INDEX IF NOT EXISTS idx_timeline_order ON Project_timeline_table(step_order);

-- =====================================================
-- 6. Project_timeline_template_table - 流程模板表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_timeline_template_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    template_name TEXT NOT NULL,
    step_name TEXT NOT NULL,
    step_order INTEGER DEFAULT 0,
    default_duration_days INTEGER DEFAULT 7,
    description TEXT,
    is_required INTEGER DEFAULT 1,
    is_active INTEGER DEFAULT 1,
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 插入默认流程模板
INSERT OR IGNORE INTO Project_timeline_template_table (template_name, step_name, step_order, default_duration_days, description, is_required) VALUES
('标准项目流程', '项目立项', 1, 3, '项目启动、立项审批', 1),
('标准项目流程', '需求分析', 2, 7, '需求调研、需求确认', 1),
('标准项目流程', '方案设计', 3, 14, '技术方案、系统设计', 1),
('标准项目流程', '技术评审', 4, 3, '方案评审、技术确认', 1),
('标准项目流程', '开发实施', 5, 30, '系统开发、硬件集成', 1),
('标准项目流程', '内部测试', 6, 7, '功能测试、性能测试', 1),
('标准项目流程', '客户验收', 7, 5, '现场验收、客户确认', 1),
('标准项目流程', '项目交付', 8, 3, '文档交付、系统移交', 1),
('标准项目流程', '售后服务', 9, 365, '质保期内技术支持', 0);

-- =====================================================
-- 7. Project_member_table - 项目成员表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_member_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id TEXT NOT NULL,
    member_name TEXT NOT NULL,
    member_role TEXT,
    department TEXT,
    position TEXT,
    phone TEXT,
    email TEXT,
    workload_percent INTEGER DEFAULT 100,
    hourly_rate REAL DEFAULT 0,
    join_date DATE,
    leave_date DATE,
    is_active INTEGER DEFAULT 1,
    notes TEXT,
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    update_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    
    FOREIGN KEY (project_id) REFERENCES Project_main_table(project_id) ON DELETE CASCADE
);

-- 创建成员表索引
CREATE INDEX IF NOT EXISTS idx_member_project ON Project_member_table(project_id);
CREATE INDEX IF NOT EXISTS idx_member_name ON Project_member_table(member_name);

-- =====================================================
-- 8. Project_progress_log - 项目进度日志表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_progress_log (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id TEXT NOT NULL,
    log_date DATETIME DEFAULT CURRENT_TIMESTAMP,
    old_progress INTEGER,
    new_progress INTEGER,
    old_status TEXT,
    new_status TEXT,
    log_type TEXT DEFAULT '进度更新',
    description TEXT,
    milestone TEXT,
    operator TEXT,
    operator_ip TEXT,
    
    FOREIGN KEY (project_id) REFERENCES Project_main_table(project_id) ON DELETE CASCADE
);

-- 创建进度日志索引
CREATE INDEX IF NOT EXISTS idx_progress_log_project ON Project_progress_log(project_id);
CREATE INDEX IF NOT EXISTS idx_progress_log_date ON Project_progress_log(log_date);

-- =====================================================
-- 9. Project_document_table - 项目文档表
-- =====================================================
CREATE TABLE IF NOT EXISTS Project_document_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id TEXT NOT NULL,
    document_name TEXT NOT NULL,
    document_type TEXT,
    document_category TEXT,
    file_path TEXT,
    file_size INTEGER DEFAULT 0,
    file_extension TEXT,
    version TEXT DEFAULT '1.0',
    description TEXT,
    upload_by TEXT,
    upload_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    is_public INTEGER DEFAULT 0,
    download_count INTEGER DEFAULT 0,
    
    FOREIGN KEY (project_id) REFERENCES Project_main_table(project_id) ON DELETE CASCADE
);

-- 创建文档索引
CREATE INDEX IF NOT EXISTS idx_document_project ON Project_document_table(project_id);

-- =====================================================
-- 插入示例项目数据
-- =====================================================
INSERT OR IGNORE INTO Project_main_table (
    project_id, project_name, project_code, project_description,
    customer_name, contact_person, acceptance_unit, project_location,
    start_date, end_date, status, progress, priority,
    budget, contract_amount, category_name,
    project_manager, remarks
) VALUES
('PRJ2024001', '航天测控数据采集系统', 'HT-DAQ-2024-001', '为航天科技集团研发的高精度数据采集系统',
 '中国航天科技集团', '张工', '航天科技质量部', '北京市海淀区',
 '2024-01-15', '2024-12-31', '进行中', 65, '高',
 2500000, 2800000, '数据采集系统', '李明', '重点项目'),

('PRJ2024002', '船舶动力监测系统', 'CB-MCS-2024-001', '大型船舶动力系统实时监测平台',
 '中国船舶工业集团', '李经理', '船舶检验中心', '上海市浦东新区',
 '2024-02-01', '2024-10-31', '进行中', 45, '高',
 1800000, 2000000, '测控系统', '王强', '技术难度较高'),

('PRJ2024003', '智能电网监控升级', 'DW-AUTO-2024-001', '国家电网智能监控系统升级改造',
 '国家电网公司', '赵工', '电网调度中心', '北京市西城区',
 '2024-03-01', '2024-11-30', '进行中', 30, '普通',
 1200000, 1500000, '自动化改造', '张伟', NULL),

('PRJ2024004', '石油管道监测系统', 'SY-MCS-2024-001', '长输管道安全监测系统',
 '中国石油天然气集团', '刘经理', '油气管道公司', '新疆乌鲁木齐',
 '2024-04-15', '2025-03-31', '进行中', 20, '紧急',
 3500000, 4000000, '测控系统', '陈刚', '现场环境恶劣'),

('PRJ2023001', '轨道交通信号系统', 'GT-INTEG-2023-001', '城市轨道交通信号控制系统集成',
 '中国中车集团', '孙经理', '轨道交通验收中心', '北京市丰台区',
 '2023-06-01', '2024-03-31', '已完成', 100, '高',
 2200000, 2500000, '系统集成', '李明', '项目圆满完成'),

('PRJ2023002', '通信基站监控平台', 'TX-SOFT-2023-001', '5G基站远程监控管理平台',
 '华为技术有限公司', '陈工', '华为质量部', '深圳市龙岗区',
 '2023-08-01', '2024-02-28', '已完成', 100, '普通',
 800000, 950000, '软件开发', '王强', NULL),

('PRJ2024005', '新能源汽车测试平台', 'NY-DAQ-2024-001', '电动汽车电池测试数据采集平台',
 '比亚迪股份有限公司', '周工', '比亚迪测试中心', '深圳市坪山区',
 '2024-05-01', '2024-12-31', '已暂停', 15, '普通',
 600000, 750000, '数据采集系统', '张伟', '客户预算调整暂停'),

('PRJ2024006', '兵器试验数据系统', 'BQ-MCS-2024-001', '武器装备试验数据采集与分析系统',
 '中国兵器工业集团', '王主任', '兵器试验基地', '内蒙古包头',
 '2024-06-01', '2024-12-15', '进行中', 85, '紧急',
 4200000, 5000000, '测控系统', '陈刚', '保密项目');

-- 插入示例时间线数据
INSERT OR IGNORE INTO Project_timeline_table (project_id, step_name, step_order, status, planned_date, actual_date, description, operator) VALUES
('PRJ2024001', '项目立项', 1, '已完成', '2024-01-15', '2024-01-15', '项目启动会议召开', '李明'),
('PRJ2024001', '需求分析', 2, '已完成', '2024-01-22', '2024-01-25', '完成需求调研报告', '王工'),
('PRJ2024001', '方案设计', 3, '已完成', '2024-02-10', '2024-02-15', '技术方案评审通过', '李明'),
('PRJ2024001', '技术评审', 4, '已完成', '2024-02-20', '2024-02-22', '专家评审会议', '张主任'),
('PRJ2024001', '开发实施', 5, '进行中', '2024-03-01', NULL, '系统开发中', '开发组'),
('PRJ2024001', '内部测试', 6, '待开始', '2024-09-01', NULL, '', ''),
('PRJ2024001', '客户验收', 7, '待开始', '2024-11-01', NULL, '', ''),
('PRJ2024001', '项目交付', 8, '待开始', '2024-12-01', NULL, '', ''),
('PRJ2024001', '售后服务', 9, '待开始', '2025-01-01', NULL, '', '');

-- =====================================================
-- 创建视图 - 项目汇总视图
-- =====================================================
CREATE VIEW IF NOT EXISTS View_project_summary AS
SELECT 
    p.id,
    p.project_id,
    p.project_name,
    p.project_code,
    p.customer_name,
    p.contact_person,
    p.acceptance_unit,
    p.project_location,
    p.start_date,
    p.end_date,
    p.status,
    p.progress,
    p.priority,
    p.budget / 10000 AS budget_wan,
    p.contract_amount / 10000 AS contract_wan,
    p.category_name,
    p.project_manager,
    CASE 
        WHEN p.status = '已完成' THEN 0
        WHEN date(p.end_date) < date('now') THEN -1
        ELSE julianday(p.end_date) - julianday('now')
    END AS days_remaining,
    p.create_time,
    p.update_time
FROM Project_main_table p
WHERE p.is_deleted = 0
ORDER BY p.start_date DESC;

-- =====================================================
-- 创建触发器 - 自动更新update_time
-- =====================================================
CREATE TRIGGER IF NOT EXISTS trg_project_update_time
AFTER UPDATE ON Project_main_table
BEGIN
    UPDATE Project_main_table SET update_time = CURRENT_TIMESTAMP WHERE id = NEW.id;
END;

CREATE TRIGGER IF NOT EXISTS trg_timeline_update_time
AFTER UPDATE ON Project_timeline_table
BEGIN
    UPDATE Project_timeline_table SET update_time = CURRENT_TIMESTAMP WHERE id = NEW.id;
END;

-- =====================================================
-- 完成
-- =====================================================
