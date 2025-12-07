WITH female_visits AS (
        SELECT pizzeria_id, COUNT(*) AS visit_count
        FROM person_visits pv
        JOIN person p ON pv.person_id = p.id
        WHERE p.gender = 'female'
        GROUP BY pizzeria_id
    ),
    male_visits AS (
        SELECT pizzeria_id, COUNT(*) AS visit_count
        FROM person_visits pv 
        JOIN person p ON pv.person_id = p.id 
        WHERE p.gender = 'male'
        GROUP BY pizzeria_id
    )

SELECT pizzeria.name AS pizzeria_name
FROM pizzeria
JOIN  female_visits fv ON pizzeria.id = fv.pizzeria_id
JOIN male_visits mv ON pizzeria.id = mv.pizzeria_id
WHERE fv.visit_count != mv.visit_count
ORDER BY pizzeria_name;
