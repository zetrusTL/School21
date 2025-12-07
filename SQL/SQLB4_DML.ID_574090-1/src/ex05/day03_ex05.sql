(SELECT pizzeria.name AS pizzeria_name
FROM pizzeria
JOIN person_visits pv ON pv.pizzeria_id=pizzeria.id  
JOIN person p ON pv.person_id = p.id
WHERE p.name = 'Andrey')

EXCEPT 

(SELECT pizzeria.name AS pizzeria_name
FROM pizzeria
JOIN menu ON menu.pizzeria_id=pizzeria.id
JOIN person_order po ON po.menu_id=menu.id 
JOIN person p ON po.person_id=p.id AND p.name='Andrey')

ORDER BY 1;