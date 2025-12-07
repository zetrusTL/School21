CREATE TABLE map
(
    id     SERIAL PRIMARY KEY,
    point1 char(1) NOT NULL,
    point2 char(1) NOT NULL,
    cost   INT
);

INSERT INTO map (point1, point2, cost)
VALUES ('a', 'b', 10),
       ('b', 'a', 10),
       ('a', 'c', 15),
       ('c', 'a', 15),
       ('a', 'd', 20),
       ('d', 'a', 20),
       ('b', 'c', 35),
       ('c', 'b', 35),
       ('b', 'd', 25),
       ('d', 'b', 25),
       ('c', 'd', 30),
       ('d', 'c', 30);

WITH RECURSIVE tours AS (
    SELECT
        point1,
        point2,
        cost,
        ARRAY[point1, point2]::text[] AS tour,
        cost AS total_cost
    FROM map
    WHERE point1 = 'a'

    UNION ALL

    SELECT
        m.point1,
        m.point2,
        m.cost,
        t.tour || ARRAY[m.point2]::text[] AS tour,
        t.total_cost + m.cost AS total_cost
    FROM tours t
    JOIN map m ON t.point2 = m.point1
    WHERE
        m.point2 != 'a' AND
        array_length(t.tour, 1) < 4 AND
        NOT m.point2 = ANY(t.tour[2:array_length(t.tour, 1)])
),
complete_tours AS (
    SELECT
        total_cost + (SELECT cost FROM map WHERE point1 = tour[array_length(tour, 1)] AND point2 = 'a') AS total_cost,
        tour || ARRAY['a']::text[] AS tour
    FROM tours
    WHERE array_length(tour, 1) = 4
)
SELECT total_cost, tour
FROM complete_tours
WHERE total_cost = (SELECT MIN(total_cost) FROM complete_tours)
ORDER BY total_cost, tour;