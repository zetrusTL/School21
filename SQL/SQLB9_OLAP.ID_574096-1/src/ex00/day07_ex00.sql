SELECT person_id, COUNT(*) AS count_of_visits
FROM person_visits pv
JOIN person p ON pv.person_id = p.id
JOIN pizzeria pz ON pv.pizzeria_id = pz.id
GROUP BY person_id
ORDER BY 2 DESC, 1;