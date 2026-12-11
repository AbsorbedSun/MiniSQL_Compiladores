-- =====================================================================
--  CRUD: Perro, Pelicula, Articulo y Libro  (10 registros por tabla)
--
--  Compatible con MiniSQL (./minisql registros.sql) y con MySQL,
--  PostgreSQL y SQLite. Solo usa CREATE TABLE, INSERTSELECT con la
--  sintaxis comun a todos. Sin acentos ni "ñ" (la columna "año" se
--  llama "anio") para evitar problemas de codificacion y del lexer.
--
--  Los precios son multiplos de 0.25 para que no haya error de
--  redondeo con FLOAT en ningun gestor.
--
--  Ejecutar:
--    MiniSQL    : ./minisql registros.sql
--    SQLite     : sqlite3 prueba.db < registros.sql
--    PostgreSQL : psql -d <base> -f registros.sql
--    MySQL      : mysql -u <usuario> -p <base> < registros.sql
--
--  Nota: no incluye DROP TABLE al inicio porque MiniSQL no soporta
--  IF EXISTS. Si ya existen las tablas, ejecuta primero los DROP
--  que estan comentados al final del archivo.
-- =====================================================================


-- ============================ PERRO ==================================
CREATE TABLE perro (nombre TEXT, raza TEXT, genero TEXT, edad INT);

INSERT INTO perro VALUES ('Firulais', 'Labrador',        'Macho',  0);
INSERT INTO perro VALUES ('Luna',     'Pastor Aleman',   'Hembra', 3);
INSERT INTO perro VALUES ('Rocky',    'Bulldog',         'Macho',  7);
INSERT INTO perro VALUES ('Nala',     'Golden Retriever','Hembra', 0);
INSERT INTO perro VALUES ('Max',      'Beagle',          'Macho',  4);
INSERT INTO perro VALUES ('Mia',      'Chihuahua',       'Hembra', 6);
INSERT INTO perro VALUES ('Toby',     'Poodle',          'Macho',  8);
INSERT INTO perro VALUES ('Bella',    'Husky Siberiano', 'Hembra', 1);
INSERT INTO perro VALUES ('Zeus',     'Rottweiler',      'Macho',  9);
INSERT INTO perro VALUES ('Canela',   'Cocker Spaniel',  'Hembra', 5);


-- =========================== PELICULA ================================
CREATE TABLE pelicula (titulo TEXT, director TEXT, anio INT);

INSERT INTO pelicula VALUES ('El Padrino',                  'Francis Ford Coppola', 1972);
INSERT INTO pelicula VALUES ('Pulp Fiction',                'Quentin Tarantino',    1994);
INSERT INTO pelicula VALUES ('Titanic',                     'James Cameron',        1997);
INSERT INTO pelicula VALUES ('Inception',                   'Christopher Nolan',    2010);
INSERT INTO pelicula VALUES ('Parasite',                    'Bong Joon-ho',         2019);
INSERT INTO pelicula VALUES ('Jurassic Park',               'Steven Spielberg',     1993);
INSERT INTO pelicula VALUES ('Pan''s Labyrinth',            'Guillermo del Toro',   2006);
INSERT INTO pelicula VALUES ('Gravity',                     'Alfonso Cuaron',       2013);
INSERT INTO pelicula VALUES ('Amores Perros',               'Alejandro G. Inarritu',2000);
INSERT INTO pelicula VALUES ('The Shawshank Redemption',    'Frank Darabont',       1994);


-- =========================== ARTICULO ================================
CREATE TABLE articulo (nombre TEXT, precio FLOAT, cantidad INT, descripcion TEXT);

INSERT INTO articulo VALUES ('Laptop',          15999.75, 10, 'Laptop 15 pulgadas, 16 GB de RAM');
INSERT INTO articulo VALUES ('Mouse inalambrico',  249.50, 50, 'Mouse optico con receptor USB');
INSERT INTO articulo VALUES ('Teclado mecanico',   899.25, 25, 'Teclado con switches azules');
INSERT INTO articulo VALUES ('Monitor',           3499.00, 15, 'Monitor LED de 24 pulgadas');
INSERT INTO articulo VALUES ('Audifonos',          599.75, 40, 'Audifonos con microfono');
INSERT INTO articulo VALUES ('Memoria USB',        149.00, 100,'Memoria USB de 64 GB');
INSERT INTO articulo VALUES ('Webcam',             799.50, 20, 'Camara web Full HD');
INSERT INTO articulo VALUES ('Impresora',         2399.00,  8, 'Impresora multifuncional de tinta');
INSERT INTO articulo VALUES ('Disco duro externo', 1299.25, 30, 'Disco duro portatil de 1 TB');
INSERT INTO articulo VALUES ('Bocinas',            449.75, 35, 'Bocinas estereo con cable de 3.5 mm');


-- ============================= LIBRO =================================
CREATE TABLE libro (autor TEXT, editorial TEXT, titulo TEXT, anio INT);

INSERT INTO libro VALUES ('Gabriel Garcia Marquez', 'Sudamericana',    'Cien anios de soledad',        1967);
INSERT INTO libro VALUES ('Miguel de Cervantes',    'Francisco de Robles', 'Don Quijote de la Mancha',  1605);
INSERT INTO libro VALUES ('Octavio Paz',            'Fondo de Cultura Economica', 'El laberinto de la soledad', 1950);
INSERT INTO libro VALUES ('Juan Rulfo',             'Fondo de Cultura Economica', 'Pedro Paramo',        1955);
INSERT INTO libro VALUES ('George Orwell',          'Secker and Warburg', '1984',                        1949);
INSERT INTO libro VALUES ('Antoine de Saint-Exupery','Reynal and Hitchcock', 'El principito',            1943);
INSERT INTO libro VALUES ('Isabel Allende',         'Plaza y Janes',   'La casa de los espiritus',       1982);
INSERT INTO libro VALUES ('Carlos Fuentes',         'Joaquin Mortiz',  'La muerte de Artemio Cruz',      1962);
INSERT INTO libro VALUES ('Laura Esquivel',         'Planeta',         'Como agua para chocolate',       1989);
INSERT INTO libro VALUES ('Jorge Luis Borges',      'Sur',             'Ficciones',                      1944);


SELECT * FROM perro;
SELECT * FROM perro WHERE edad = 0;

SELECT * FROM libro;
SELECT * FROM libro WHERE anio < 2000;

SELECT * FROM pelicula;
SELECT * FROM pelicula WHERE anio > 2000;


SELECT * FROM articulo;
SELECT * FROM articulo WHERE precio < 1000;

-- SELECT * FROM perro ORDER BY nombre;
-- SELECT titulo, anio FROM pelicula WHERE anio > 2000 ORDER BY anio DESC;
-- SELECT nombre, precio FROM articulo WHERE precio < 1000 ORDER BY precio;
-- SELECT COUNT(*) FROM libro;
--
-- UPDATE perro SET edad = edad + 1 WHERE nombre = 'Firulais';
-- UPDATE articulo SET cantidad = 60 WHERE nombre = 'Mouse inalambrico';
--
-- DELETE FROM pelicula WHERE anio < 1980;
-- DELETE FROM libro WHERE anio < 1900;
--
-- DROP TABLE perro;
-- DROP TABLE pelicula;
-- DROP TABLE articulo;
-- DROP TABLE libro;
