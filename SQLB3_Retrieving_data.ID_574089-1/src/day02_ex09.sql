SELECT person.name 
FROM person
JOIN person_order po1 ON po1.person_id = person.id
JOIN menu m1 ON po1.menu_id = m1.id AND m1.pizza_name = 'pepperoni pizza'
JOIN person_order po2 ON po2.person_id = person.id
JOIN menu m2 ON po2.menu_id = m2.id AND m2.pizza_name = 'cheese pizza'
WHERE gender = 'female'
ORDER BY person.name;