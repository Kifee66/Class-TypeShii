--Single line comment
/*
multi
line
comment
*/


SELECT db_id('Test1')

--CReate Database
IF (DB_ID('Test1')) IS NULL 
--BEGIN 
	CREATE Database Test1;
--END 
GO

USE [Test1];
GO 

/*
DatabaseName: Test1
Department(DeptID, DeptName)
Employee( EmpID, EmpSurname,EmpOtherNames,EmpAddr,EmpCounty, EmpTown,EmpDOB,EmpEmail,EmpPhoneNo,DeptID)
*/

--CReate Dept table
--SELECT OBJECT_ID('Department')
--SELECT * FROM information_schema.TABLES t

IF OBJECT_ID('Department') IS NULL 
	CREATE TABLE Department
	(
		DeptID SMALLINT IDENTITY (1,1) CONSTRAINT PK_Department PRIMARY KEY,
		DeptName VARCHAR(100) NOT NULL 
	);
GO

--Employee( EmpID, EmpSurname,EmpOtherNames,EmpAddr,EmpCounty, EmpTown,EmpDOB,EmpEmail,EmpPhoneNo,DeptID)

IF OBJECT_ID('Employee') IS NULL 
	CREATE TABLE Employee
	(
		EmpID SMALLINT IDENTITY CONSTRAINT PK_Employee PRIMARY KEY,
		EmpSurname	NVARCHAR(50) NOT NULL,
		EmpOtherNames NVARCHAR(100) NOT NULL,
		EmpAddr	NVARCHAR(100),
		EmpCounty VARCHAR(50),
		EmpTown VARCHAR(100),
		EmpDOB DATE DEFAULT '1900-01-01',
		EmpEmail VARCHAR(100) NOT NULL,
		EmpPhoneNo VARCHAR(20) NOT NULL,
		DeptID SMALLINT CONSTRAINT FK_Employee_Department FOREIGN KEY REFERENCES Department(DeptID)
	);
GO 

SELECT * FROM dbo.Department 
SELECT * FROM dbo.Employee 


--populate the tables
INSERT INTO dbo.Department(DeptName)
VALUES ('Human Resources'),('Procurement'),('Finance'),('Legal'),('IT');

--Employees
INSERT INTO dbo.Employee(EmpSurname,EmpOthernames,EmpAddr,EmpCounty,EmpTown,EmpDob,EmpEmail,EmpPhoneNo,DeptID)
VALUES('Kimani','Peter','P.O. Box 23198-00900','Nakuru','Nakuru','2000-01-01','pKimani@yahoo.com','07523256987',1),
('Atieno','Beryl','P.O. Box 020-300','Kisumu','Migori','1998-10-21','batieno@yahoo.com','0733568978',2),
('Ahmed','Mariyam','P.O. Box 333-100','Garrisa','Garrisa','1995-04-21','mariyamah@gmail.com','0111546325',2),
('Wekesa','Wafula','P.O. Box 563-700','Webuye','Webuye','2002-11-16','wwekesa@gmail.com','0724658978',3);

SELECT * FROM dbo.Employee WHERE EmpCounty = 'Nakuru'

SELECT 1 + 1 AS [Result]
SELECT 'Peter ' + 'Njenga' AS [Result]

SELECT EmpSurname + ' ' + EmpOthernames AS [Full Name], EmpTown, EmpEmail, EmpPhoneNo
FROM dbo.Employee 
WHERE EmpCounty = 'Nakuru'

/*
UPDATE <table_name> SET col1 = Value1, ..., Coln = Valuen
WHERE <Condition>
*/




UPDATE dbo.Employee SET EmpCounty = 'Bungoma' WHERE EmpID = 8;

SELECT * FROM dbo.Employee e

DELETE FROM dbo.Employee WHERE EmpID = 8;


