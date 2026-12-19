IF DB_ID ('TestJoins') IS NULL 
	CREATE database TestJoins;
GO

USE [TestJoins]
GO

/*
CREATE 2 tables customer AND ORDER

INNER JOIN
LEFT JOIN
RIGHT JOIN
FULL JOIN / UNION (LEFT AND the RIGHT JOIN)

We will have FOREIGN keys but we will NOT enable RI to appreciate the different workings of the JOins
*/

SELECT * FROM information_schema.TABLES

IF NOT EXISTS(SELECT 1 FROM information_schema.TABLES WHERE TABLE_NAME = 'Customer')
	CREATE TABLE Customer
	(
		CustID SMALLINT IDENTITY (1000,10) CONSTRAINT PK_Customer PRIMARY KEY,
		CustName VARCHAR(80) NOT NULL,
		CustAddr VARCHAR(100) NOT NULL,
		CustEmail VARCHAR(60),
		CustPhoneNo VARCHAR(20)
	);
GO

IF NOT EXISTS(SELECT 2 FROM information_schema.TABLES WHERE TABLE_NAME = 'Orders')
	CREATE TABLE Orders
	(
		OrderID INT IDENTITY CONSTRAINT PK_Orders PRIMARY KEY,
		OrderDate DATE NOT NULL, CONSTRAINT CHK_OrderDate CHECK(OrderDate <= GETDATE()),
		OrderStatus VARCHAR(15) CONSTRAINT DF_OrderStatus DEFAULT('Open')
								CONSTRAINT CHK_OrderStatus CHECK(OrderStatus IN ('Open','Complete','Cancelled')),
		CustID SMALLINT
	);
GO 

SELECT * FROM dbo.Customer
SELECT * FROM dbo.orders

--Populate the data
INSERT INTO dbo.Customer(CustName,CustAddr,CustEmail,CustPhoneNo)
VALUES('Peter Omondi','256, Nyamira','pomondi@yahoo.com','0722895631'),
('Mercy Kerubo','100, kilgoris','mkerubo23@gmail.com','0111158975'),
('Abdi Mohamed','8976, Wajir','amohamed234@gmail.com','0711568978'),
('Lucy Anyango','678, SIaya','luanyango@yahoo.com','0712589647');

--Orders
INSERT INTO dbo.Orders(OrderDate,OrderStatus,CustID)
VALUES('2025-10-20','complete',1000),
('2025-10-25','cancelled',1000),
('2025-10-20','complete',1020),
('2025-12-01','complete',1020),
('2025-12-12','complete',1100),
('2025-12-12','complete',1050);

INSERT INTO dbo.Orders(OrderDate,OrderStatus,CustID)
VALUES('2025-10-20','Complete',1000)

--JOINs
/*
SELECT col1, ..., coln
FROM <table1>
(INNER/LEFT/RIGHT/FULL) JOIN <Table2> ON <Criteria>
.
.
.
JOIN <Tablen> ON <Criteria>

*/
--CustName,CustEmail,CustPhoneNo,OrderDate,OrderStatus
/*
INNER JOIN works the same way AS a WHERE clause.
It returns exact matches IN both tables.
*/

SELECT * FROM dbo.Customer
SELECT * FROM dbo.orders

--Where clause
SELECT CustName,CustEmail,CustPhoneNo,OrderID,OrderDate,OrderStatus
FROM dbo.Customer, orders
WHERE orders.CustID = Customer.CustID

--INNER JOIN
SELECT c.CustName,c.CustEmail,c.CustPhoneNo,o.OrderID,o.OrderDate,o.OrderStatus
FROM dbo.Customer c
INNER JOIN dbo.Orders o ON o.CustID = c.CustID

--LEFT JOIN
/*
RETURN ALL ROWS IN the LEFT TABLE regardless of matches IN the RIGHT table
*/

SELECT c.CustName,c.CustEmail,c.CustPhoneNo,o.OrderID,o.OrderDate,o.OrderStatus
FROM dbo.Customer c
LEFT JOIN dbo.Orders o ON o.CustID = c.CustID

--RIGHT JOIN
/*
RETURN ALL ROWS IN the RIGHT TABLE regardless of matches IN the LEFT table
*/

SELECT c.CustName,c.CustEmail,c.CustPhoneNo,o.OrderID,o.OrderDate,o.OrderStatus
FROM dbo.Customer c
RIGHT JOIN dbo.Orders o ON o.CustID = c.CustID

--FULL JOIN
/*
RETURN ALL ROWS regardless of matches (COmbination of the LEFT AND the RIGHT JOIN)
*/

SELECT c.CustName,c.CustEmail,c.CustPhoneNo,o.OrderID,o.OrderDate,o.OrderStatus
FROM dbo.Customer c
FULL JOIN dbo.Orders o ON o.CustID = c.CustID

SELECT c.CustName,c.CustEmail,c.CustPhoneNo,o.OrderID,o.OrderDate,o.OrderStatus
FROM dbo.Customer c
LEFT JOIN dbo.Orders o ON o.CustID = c.CustID

UNION

SELECT c.CustName,c.CustEmail,c.CustPhoneNo,o.OrderID,o.OrderDate,o.OrderStatus
FROM dbo.Customer c
RIGHT JOIN dbo.Orders o ON o.CustID = c.CustID

--list all customers that are yet to make any orders
SELECT c.*
FROM dbo.Customer c
LEFT JOIN dbo.Orders o ON o.CustID = c.CustID
WHERE o.OrderID IS NULL 

SELECT c.CustID,c.CustName,c.CustEmail,c.CustPhoneNo, COUNT(o.OrderID) AS [NoOfOrdersPlaced]
FROM dbo.Customer AS c
LEFT JOIN dbo.Orders AS o ON o.CustID = c.CustID
GROUP BY c.CustID,c.CustName,c.CustEmail,c.CustPhoneNo
ORDER BY [NoOfOrdersPlaced] DESC 


