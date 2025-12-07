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
    OR total_cost = (SELECT MAX(total_cost) FROM complete_tours)
ORDER BY total_cost, tour;