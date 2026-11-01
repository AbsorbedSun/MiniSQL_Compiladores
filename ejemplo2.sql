-- ===========================================================
--  MiniSQL, parte 2: ORDER BY, COUNT(*) y persistencia (SAVE / LOAD)
--  Ejecutar con:   ./minisql ejemplo2.sql
-- ===========================================================
CREATE TABLE productos (id INT, nombre TEXT, precio FLOAT, stock INT);
INSERT INTO productos VALUES (1, 'Lápiz',    2.5,  100);
INSERT INTO productos VALUES (2, 'Cuaderno', 35,    40);
INSERT INTO productos VALUES (3, 'Regla',    12,    0);
INSERT INTO productos VALUES (4, 'Borrador', 4.75,  60);

-- ORDER BY (ASC por omision, DESC para descendente)
SELECT nombre, precio FROM productos ORDER BY precio DESC;
SELECT * FROM productos WHERE stock > 0 ORDER BY nombre;

-- COUNT(*) (acepta WHERE)
SELECT COUNT(*) FROM productos;
SELECT COUNT(*) FROM productos WHERE stock = 0;

-- Persistencia: guardar, borrar todo y recuperar
SAVE 'respaldo.sql';
DROP TABLE productos;
SHOW TABLES;
LOAD 'respaldo.sql';
SELECT * FROM productos ORDER BY id;
