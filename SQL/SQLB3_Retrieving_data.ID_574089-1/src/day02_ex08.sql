SELECT person.name
FROM person
JOIN person_order ON person_order.person_id = person.id
JOIN menu ON person_order.menu_id = menu.id AND
 (menu.pizza_name = 'mushroom pizza' OR menu.pizza_name = 'pepperoni pizza')
WHERE (address = 'Moscow' OR address = 'Samara') AND gender = 'male'
ORDER BY person.name DESC;