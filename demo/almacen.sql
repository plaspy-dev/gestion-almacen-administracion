SET SESSION sql_mode='';
SET NAMES utf8mb4;
CREATE TABLE IF NOT EXISTS shared (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	nombre VARCHAR(255) NOT NULL,
	descripcion TEXT,
	nReservado INT,
	szReservado TEXT,
	PRIMARY KEY(id),
	INDEX name (nReservado)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS productos (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	nombre VARCHAR(255) NOT NULL,
	descripcion VARCHAR(255),
	unidad VARCHAR(255),
	nReservado INT,
	PRIMARY KEY(id)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS terceros (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	codigo BIGINT NOT NULL,
	nombre VARCHAR(255),
	direccion VARCHAR(255),
	telefono VARCHAR(255),
	contacto VARCHAR(255),
	tipo BIGINT,
	nReservado INT,
	PRIMARY KEY(id)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS entrada0 (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	numero VARCHAR(255),
	fecha date,
	proveedor BIGINT REFERENCES terceros(id),
	proveedora BIGINT REFERENCES terceros(id),
	tipo INT,
	nReservado INT,
	PRIMARY KEY(id)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS salida0 (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	numero VARCHAR(255),
	fecha date,
	destino BIGINT REFERENCES terceros(id),
	destinoa BIGINT REFERENCES terceros(id),
	tipo INT,
	nReservado INT,
	PRIMARY KEY(id)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS entradaitems0 (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	entrada BIGINT NOT NULL REFERENCES entrada(id),
	item BIGINT NOT NULL REFERENCES productos(id),
	cantidad FLOAT,
	lote VARCHAR(255),
	tipo INT,
	nReservado INT,
	PRIMARY KEY(id)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS salidaitems0 (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	salida BIGINT NOT NULL REFERENCES salida(id),
	item BIGINT NOT NULL REFERENCES productos(id),
	cantidad FLOAT,
	lote VARCHAR(255),
	tipo INT,
	nReservado INT,
	PRIMARY KEY(id)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS aestado0 (
	
	item 	BIGINT NOT NULL REFERENCES productos(id),
	lote	 VARCHAR(255),
	cantidad FLOAT,
	PRIMARY KEY(item,lote)
) ENGINE=MyISAM;

CREATE TABLE grupo (
    id INT PRIMARY KEY AUTO_INCREMENT,
    nombre VARCHAR(120) NOT NULL,
    descripcion VARCHAR(160)
);
CREATE TABLE permisos (
    grupo INT NOT NULL,
    clase VARCHAR(80) NOT NULL,
    permiso INT NOT NULL,
    PRIMARY KEY (grupo, clase)
);
CREATE TABLE usuarios (
    id INT PRIMARY KEY AUTO_INCREMENT,
    login VARCHAR(80) NOT NULL UNIQUE,
    nombre VARCHAR(120) NOT NULL,
    descripcion VARCHAR(160),
    grupo INT NOT NULL,
    vigencia DATETIME NULL,
    expira INT DEFAULT 0,
    ucambio DATETIME NULL,
    acceso DATETIME NULL,
    autonumerico INT DEFAULT 0,
    estado INT DEFAULT 1
);
CREATE TABLE usuariosh (
    usuario INT NOT NULL,
    dia INT NOT NULL,
    entrada INT NOT NULL,
    salida INT NOT NULL,
    PRIMARY KEY (usuario, dia, entrada)
);

INSERT INTO productos (id,nombre,descripcion,unidad) VALUES (501,'Arroz demo','Producto ficticio','kg');
INSERT INTO terceros (id,codigo,nombre,tipo) VALUES (601,8001,'Proveedor Demo',2);
INSERT INTO grupo (id,nombre,descripcion) VALUES (2,'Consulta demo','Grupo ficticio');
INSERT INTO permisos (grupo,clase,permiso) VALUES (2,'CMasterProveedoresView',1),(2,'CTemplateView',1);
INSERT INTO usuarios (id,login,nombre,descripcion,grupo) VALUES (401,'consulta_demo','Operador ficticio','0',2);
INSERT INTO shared (id,nombre,descripcion,nReservado,szReservado) VALUES (401,'consulta_demo','0',2,'2');
