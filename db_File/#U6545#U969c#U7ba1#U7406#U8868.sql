-- ============================================
-- 故障清单数据表 (Malfunction Management Tables)
-- 表名首字母大写
-- ============================================

-- 故障主表
CREATE TABLE IF NOT EXISTS Malfunction_main_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    issue_id TEXT UNIQUE NOT NULL,           -- 问题ID (如 ISSUE-2024-0001)
    title TEXT NOT NULL,                      -- 问题标题
    description TEXT,                         -- 问题描述
    project_name TEXT,                        -- 故障项目
    location TEXT,                            -- 故障场地
    
    priority TEXT DEFAULT '普通',             -- 优先级：紧急/高/普通/低
    severity TEXT DEFAULT '一般',             -- 严重程度：致命/严重/一般/轻微
    status TEXT DEFAULT '待处理',             -- 状态：待处理/处理中/待验证/已解决/已关闭/已拒绝
    
    reporter TEXT,                            -- 报告人
    assignee TEXT,                            -- 责任人/指派人
    report_date DATE,                         -- 报告日期
    due_date DATE,                            -- 预期解决日期
    resolved_date DATE,                       -- 实际解决日期
    
    category TEXT DEFAULT 'Bug',              -- 问题分类：Bug/需求/优化/咨询
    module TEXT,                              -- 所属模块
    source_type TEXT,                         -- 来源类型
    source_id TEXT,                           -- 来源ID
    
    solution TEXT,                            -- 解决方案
    impact_assessment TEXT,                   -- 影响评估
    related_docs TEXT,                        -- 相关文档
    
    progress INTEGER DEFAULT 0,               -- 处理进度 (0-100)
    labels TEXT,                              -- 标签
    remarks TEXT,                             -- 备注
    
    is_deleted INTEGER DEFAULT 0,             -- 软删除标记
    create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    update_time DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 故障时间线表（记录操作历史）
CREATE TABLE IF NOT EXISTS Malfunction_timeline_table (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    issue_id TEXT NOT NULL,                   -- 关联的问题ID
    action_type TEXT NOT NULL,                -- 操作类型：创建/编辑/状态变更/指派/评论等
    content TEXT,                             -- 操作内容/评论内容
    operator TEXT,                            -- 操作人
    action_time DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 创建索引
CREATE INDEX IF NOT EXISTS idx_malfunction_issue_id ON Malfunction_main_table(issue_id);
CREATE INDEX IF NOT EXISTS idx_malfunction_status ON Malfunction_main_table(status);
CREATE INDEX IF NOT EXISTS idx_malfunction_priority ON Malfunction_main_table(priority);
CREATE INDEX IF NOT EXISTS idx_malfunction_assignee ON Malfunction_main_table(assignee);
CREATE INDEX IF NOT EXISTS idx_malfunction_category ON Malfunction_main_table(category);
CREATE INDEX IF NOT EXISTS idx_malfunction_due_date ON Malfunction_main_table(due_date);
CREATE INDEX IF NOT EXISTS idx_malfunction_project ON Malfunction_main_table(project_name);
CREATE INDEX IF NOT EXISTS idx_timeline_issue_id ON Malfunction_timeline_table(issue_id);

-- 示例数据
INSERT INTO Malfunction_main_table (issue_id, title, description, project_name, location, priority, severity, status, reporter, assignee, report_date, due_date, category, module, progress, solution)
VALUES 
('ISSUE-2024-0001', '系统启动失败', '系统在启动时报错，无法正常初始化', '襟翼控制器测试', '三号厂房', '高', '严重', '处理中', '张三', '李四', '2024-01-15', '2024-01-22', 'Bug', '启动模块', 30, ''),
('ISSUE-2024-0002', '数据显示异常', '表格数据刷新后显示不正确', '液压试验台', '实验室A', '普通', '一般', '待处理', '王五', '张三', '2024-01-16', '2024-01-25', 'Bug', '显示模块', 0, ''),
('ISSUE-2024-0003', '增加导出功能', '需要增加Excel导出功能', '通用测试平台', '办公室', '低', '轻微', '已解决', '李四', '王五', '2024-01-10', '2024-01-20', '需求', '导出模块', 100, '已完成Excel导出功能开发');
