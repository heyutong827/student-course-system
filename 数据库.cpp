-- ====================== 完整源码开始 ======================
-- 1. 创建并切换数据库
CREATE DATABASE StudentCourseDB;
GO
USE StudentCourseDB;
GO

-- 2. 创建教师表
CREATE TABLE Teacher(
T_id CHAR(6) PRIMARY KEY,
T_name VARCHAR(20) NOT NULL,
T_title VARCHAR(10)
);
GO

-- 3. 创建学生表
CREATE TABLE Student(
S_id CHAR(10) PRIMARY KEY,
S_name VARCHAR(20) NOT NULL,
S_major VARCHAR(30),
S_class VARCHAR(10),
S_phone CHAR(11)
);
GO

-- 4. 创建课程表
CREATE TABLE Course(
C_id CHAR(6) PRIMARY KEY,
C_name VARCHAR(30) NOT NULL,
C_credit TINYINT,
C_hour TINYINT,
T_id CHAR(6),
FOREIGN KEY(T_id) REFERENCES Teacher(T_id)
);
GO

-- 5. 创建选课记录表（含值域约束、唯一选课约束、默认选课时间）
CREATE TABLE SC(
SC_id INT IDENTITY(1,1) PRIMARY KEY,
S_id CHAR(10),
C_id CHAR(6),
Score TINYINT CHECK(Score BETWEEN 0 AND 100),
SC_time DATETIME DEFAULT GETDATE(),
FOREIGN KEY(S_id) REFERENCES Student(S_id),
FOREIGN KEY(C_id) REFERENCES Course(C_id),
UNIQUE(S_id,C_id) -- 限制同一学生不可重复选同一门课程
);
GO

-- 6. 索引优化：为高频查询字段创建索引
-- 课程表教师编号索引
CREATE INDEX IX_Course_Tid ON Course(T_id);
GO
-- 选课表学生、课程联合查询索引
CREATE INDEX IX_SC_Sid_Cid ON SC(S_id,C_id);
GO

-- 7. 创建视图：学生选课成绩详情视图
CREATE VIEW v_StudentScore
AS
SELECT s.S_id,s.S_name,c.C_name,sc.Score,sc.SC_time
FROM Student s
JOIN SC sc ON s.S_id=sc.S_id
JOIN Course c ON sc.C_id=c.C_id;
GO

-- 8. 创建存储过程：根据课程号统计选课人数与平均分
CREATE PROCEDURE Pro_CourseStat
@cid CHAR(6)
AS
BEGIN
SELECT COUNT(*) AS 选课人数,AVG(Score) AS 课程平均分
FROM SC 
WHERE C_id=@cid;
END
GO

-- 9. 创建触发器：删除课程时联动删除对应选课记录
CREATE TRIGGER Tri_DelCourse
ON Course INSTEAD OF DELETE
AS
BEGIN
-- 先删除该课程所有选课记录
DELETE SC FROM SC JOIN deleted d ON SC.C_id=d.C_id;
-- 再删除课程信息
DELETE Course FROM Course JOIN deleted d ON Course.C_id=d.C_id;
END
GO

-- ====================== 业务测试代码 ======================
-- 10. 插入测试教师数据
INSERT INTO Teacher(T_id,T_name,T_title) 
VALUES ('T00001','李老师','副教授');
GO

-- 11. 插入测试学生数据
INSERT INTO Student(S_id,S_name,S_major,S_class,S_phone) 
VALUES ('2026001','张三','智能科学与技术','智科2班','13800138000');
GO

-- 12. 插入测试课程数据
INSERT INTO Course(C_id,C_name,C_credit,C_hour,T_id)
VALUES ('C00001','数据库原理与技术',4,64,'T00001');
GO

-- 13. 学生选课、录入成绩测试
INSERT INTO SC(S_id,C_id,Score)
VALUES ('2026001','C00001',85);
GO

-- 14. 视图查询测试：查询学生选课成绩
SELECT * FROM v_StudentScore;
GO

-- 15. 存储过程调用测试：统计指定课程选课情况
EXEC Pro_CourseStat @cid='C00001';
GO

-- 16. 基础查询语句
-- 查询所有学生信息
SELECT * FROM Student;
-- 查询所有课程及授课教师
SELECT * FROM Course;
-- 查询所有选课记录
SELECT * FROM SC;

-- ====================== 完整源码结束 ======================
