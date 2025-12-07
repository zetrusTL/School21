SELECT pizzeria.name AS pizzeria_name
FROM pizzeria
JOIN menu ON menu.pizzeria_id = pizzeria.id
JOIN person_order po ON po.menu_id = menu.id
JOIN person ON po.person_id = person.id
GROUP BY pizzeria.name
HAVING COUNT(DISTINCT person.gender) = 1
ORDER BY pizzeria_name;