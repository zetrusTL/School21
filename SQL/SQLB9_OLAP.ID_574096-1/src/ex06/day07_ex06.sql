SELECT pz.name,
       COUNT(po.id) AS count_of_orders,
       ROUND(AVG(menu.price),2) AS average_price,
       MAX(menu.price) AS max_price,
       MIN(menu.price) AS min_price
FROM pizzeria pz
JOIN menu ON menu.pizzeria_id = pz.id
JOIN person_order po ON po.menu_id = menu.id
GROUP BY pz.name
ORDER BY 1;

