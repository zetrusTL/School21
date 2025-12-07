CREATE
MATERIALIZED VIEW mv_dmitriy_visits_and_eats AS
SELECT pizzeria.name
FROM pizzeria
         JOIN menu ON menu.pizzeria_id = pizzeria.id AND price < 800
         JOIN person_visits ON person_visits.pizzeria_id = pizzeria.id
    AND visit_date = '2022-01-08'
         JOIN person ON person_visits.person_id = person.id AND person.name = 'Dmitriy';


SELECT *
FROM mv_dmitriy_visits_and_eats;
