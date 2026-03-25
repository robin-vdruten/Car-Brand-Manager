DELIMITER $$

CREATE PROCEDURE UpdatePk(
    IN p_ModelTypeID INT,
    IN p_NewPk INT
)
BEGIN

    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
    END;	
START TRANSACTION;
    UPDATE tblModelType
    SET Pk = p_NewPk
    WHERE ID = p_ModelTypeID;
COMMIT;
END $$

DELIMITER ;

DELIMITER $$

CREATE PROCEDURE MakeCar(
    IN p_Type VARCHAR(255),
    IN p_Model VARCHAR(255),
    IN p_Merk INT,
    IN p_PK INT
)
BEGIN
	
    DECLARE mod_id INT;
    DECLARE type_id INT;
	
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
    	ROLLBACK;
    END;	

START TRANSACTION;

    INSERT INTO tblModel (Model, Merk_ID)
    VALUES (p_Model, p_Merk);
    SET mod_id = LAST_INSERT_ID();

    INSERT INTO tblType (Type)
    VALUES (p_Type);
    SET type_id = LAST_INSERT_ID();

    INSERT INTO tblModelType (Model_ID, Type_ID, Pk)
    VALUES (mod_id, type_id, p_PK);  
COMMIT;
END $$

DELIMITER ;


DELIMITER $$

CREATE PROCEDURE DeleteCar(
	IN p_ModelTypeID INT
)
Begin
	
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK; 
    END;	
    
START TRANSACTION;
	DELETE FROM tblModelType
	WHERE ID = p_ModelTypeID;
COMMIT;
END $$
	
DELIMITER ;

