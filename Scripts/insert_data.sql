INSERT INTO tblLand (Land)
VALUES 
("Engeland"),
("Verenigde Staten"),
("Duitsland"),
("Italië"),
("Japan"),
("Frankrijk");

INSERT INTO tblStad (Stad, Land_ID)
VALUES 
("Gaydon", 1), 
("Ingolstadt", 3),
("München", 3),
("Detroit", 2),
("Auburn Hills", 2),
("Torino", 4),
("Dearborn", 2),
("Sant'Agata Bolognese", 4),
("Aichi", 5),
("Norfolk", 1),
("Hiroshima", 5),
("Stuttgart", 3),
("Tokio", 5),
("Zuffenhausen", 3),
("Parijs", 6),
("Gunma", 5),
("Wolfsburg", 3);




INSERT INTO tblMerk (Merk, Stad_ID, imige)
VALUES
('Aston Martin', 1, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Aston-Martin.png')),
('Audi', 2, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Audi.png')),
('BMW', 3, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/BMW.png')),
('Cadillac', 4, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Cadillac.png')),
('Chevrolet', 4, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Chevrolet.png')),
('Dodge', 5, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/dodge.png')),
('Fiat', 6, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Fiat.png')),
('Ford', 7, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Ford.png')),
('Lamborghini', 8, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Lamborghini.png')),
('Lexus', 9, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Lexus.png')),
('Lotus', 10, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Lotus.png')),
('Mazda', 11, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Mazda.png')),
('Mercedes-Benz', 12, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Mercedes.png')),
('Mitsubishi', 13, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Mitsubishi.png')),
('Pontiac', 4, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Pontiac.png')),
('Porsche', 14, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Porsche.png')),
('Renault', 15, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Renault.png')),
('Subaru', 16, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Subaru.png')),
('Toyota', 13, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Toyota.png')),
('Vauxhall', 4, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Vauxhall.png')),
('Volkswagen', 17, LOAD_FILE('C:/Users/maxhe/AppData/Roaming/DBeaverData/workspace6/General/Scripts/database-prac3/blobs/Volkswagen.png'));


-- MODEL
INSERT INTO tblModel (Model, Merk_ID)
VALUES
('DB9', 1),
('TT', 2),
('A3', 2),
('A4', 2),
('M3', 3),
('CTS', 4),
('Cobalt', 5),
('Corvette', 5),
('Camaro', 5),
('Viper', 6),
('Punto', 7),
('GT', 8),
('Mustang', 8),
('Gallardo', 9),
('Murciélago', 9),
('IS', 10),
('Elise', 11),
('RX', 12),
('SL', 13),
('SL65', 13),
('CLK', 13),
('CLS55', 13),
('SLR', 13),
('Eclipse', 14),
('Lancer', 14),
('GTO', 15),
('Cayman', 16),
('911', 16),
('Carrera', 16),
('Clio', 17),
('Impreza', 18),
('Supra', 19),
('Monaro', 20),
('Golf', 21);

-- TYPE (corrected order and names)
INSERT INTO tblType (Type)
VALUES
(''),                       -- DB9
('3.2 quattro'),
('3.2 FSI quattro'),
('GTR (E46)'),
('SS'),
('C5'),
('C6'),
('C6R'),
('SRT-10'),
('GT'),
('300'),
('-8'),
('-7'),
('500'),
('AMG'),
('McLaren'),
('Evolution VIII'),
('S'),
('Carrera S'),
('GT3'),
('GT2'),
('Turbo S'),
('GT'),
('V6'),
('WRX'),
('GTI'),
('300'),
('VRX');

INSERT INTO tblModelType (Model_ID, Type_ID, Pk)
VALUES
-- Aston Martin
(1, 1, 455),              -- DB9 (no type)

-- Audi
(2, 2, 340),              -- TT 3.2 quattro
(3, 2, 344),              -- A3 3.2 quattro
(4, 3, 420),              -- A4 3.2 FSI quattro

-- BMW
(5, 4, 420),              -- M3 GTR (E46)

-- Cadillac
(6, 1, 400),              -- CTS (no type)

-- Chevrolet
(7, 5, 260),              -- Cobalt SS
(8, 6, 350),              -- Corvette C5
(8, 7, 400),              -- Corvette C6
(8, 8, 400),              -- Corvette C6R
(9, 5, 415),              -- Camaro SS

-- Dodge
(10, 9, 640),             -- Viper SRT-10

-- Fiat
(11, 1, 134),             -- Punto

-- Ford
(12, 1, 500),            -- GT
(13, 10, 662),            -- Mustang GT

-- Lamborghini
(14, 1, 560),             -- Gallardo
(15, 1, 641),             -- Murciélago

-- Lexus
(16, 27, 311),             -- IS 300

-- Lotus
(17, 1, 220),             -- Elise

-- Mazda
(18, 12, 250),            -- RX-8
(18, 13, 255),            -- RX-7

-- Mercedes-Benz
(19, 14, 375),            -- SL 500
(20, 15, 520),            -- SL65 AMG
(21, 14, 385),            -- CLK 500
(22, 15, 476),            -- CLS55 AMG
(23, 16, 650),            -- SLR McLaren

-- Mitsubishi
(24, 1, 195),             -- Eclipse
(25, 17, 302),            -- Lancer Evolution VIII

-- Pontiac
(26, 1, 400),             -- GTO

-- Porsche
(27, 18, 320),            -- Cayman S
(28, 19, 400),            -- 911 Carrera S
(28, 20, 450),            -- 911 GT3
(28, 21, 523),            -- 911 GT2
(28, 22, 523),            -- 911 Turbo S
(29, 23, 612),            -- Carrera GT

-- Renault
(30, 24, 255),            -- Clio V6

-- Subaru
(31, 25, 280),            -- Impreza WRX

-- Toyota
(32, 1, 330),             -- Supra (no suffix)

-- Vauxhall
(33, 28, 507),            -- Monaro GT

-- Volkswagen
(34, 26, 250);            -- Golf GTI
