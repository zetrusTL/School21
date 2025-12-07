SELECT pizza_name, price, pizzeria.name AS pizzeria_name, visit_date
FROM menu
JOIN pizzeria ON menu.pizzeria_id = pizzeria.id
JOIN person_visits pv ON pv.pizzeria_id = pizzeria.id
JOIN person ON pv.person_id=person.id AND person.name = 'Kate'
WHERE price  BETWEEN 800 AND 1000
ORDER BY 1,2,3;