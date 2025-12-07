INSERT INTO person_visits(id,person_id,pizzeria_id,visit_date)
VALUES
(
    (SELECT MAX(id) FROM person_visits) + 1,
    (SELECT id FROM person WHERE name = 'Dmitriy'),
    (SELECT id FROM pizzeria WHERE pizzeria.name = 'Best Pizza'),
    '2022-01-08'
);
 SELECT * FROM person_visits
    WHERE person_id = (SELECT id FROM person WHERE name = 'Dmitriy')
    AND pizzeria_id = (SELECT id FROM pizzeria WHERE name = 'Best Pizza')
    AND visit_date = '2022-01-08';

SELECT name FROM person
WHERE id = 9;