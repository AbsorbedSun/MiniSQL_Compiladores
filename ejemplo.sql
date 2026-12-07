-- ===========================================================
--  Demostracion de MiniSQL: CREATE / INSERT / SELECT / UPDATE / DELETE
--  Ejecutar con:   ./minisql ejemplo.sql
-- ===========================================================

-- ---------- C: CREATE (crear tabla e insertar datos) ----------
CREATE TABLE alumnos (id INT, nombre TEXT, carrera TEXT, promedio FLOAT);

INSERT INTO alumnos VALUES (1, 'Ana',   'Sistemas',  9.5);
INSERT INTO alumnos VALUES (2, 'Luis',  'Sistemas',  7.8);
INSERT INTO alumnos VALUES (3, 'José',  'Civil',     8.2);
INSERT INTO alumnos VALUES (4, 'María', 'Civil',     6.9);
INSERT INTO alumnos (id, nombre) VALUES (5, 'Pedro');   -- el resto queda en NULL

SHOW TABLES;
DESCRIBE alumnos;

-- ---------- R: READ (consultar) ----------
SELECT * FROM alumnos;
SELECT nombre, promedio FROM alumnos WHERE promedio >= 8;
SELECT * FROM alumnos WHERE carrera = 'Civil' AND promedio > 7;
SELECT nombre FROM alumnos WHERE carrera = 'Sistemas' OR id = 3;
SELECT * FROM alumnos WHERE NOT (id < 3);
SELECT * FROM alumnos WHERE promedio IS NULL;

-- ---------- U: UPDATE (actualizar) ----------
UPDATE alumnos SET promedio = promedio + 0.5 WHERE carrera = 'Civil';
UPDATE alumnos SET carrera = 'Sistemas', promedio = 8 WHERE id = 5;
SELECT * FROM alumnos;

-- ---------- D: DELETE (eliminar) ----------
DELETE FROM alumnos WHERE promedio < 8;
SELECT * FROM alumnos;
DELETE FROM alumnos;
SELECT * FROM alumnos;

DROP TABLE alumnos;
SHOW TABLES;
