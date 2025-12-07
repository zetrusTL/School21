INSERT INTO person_order (id,person_id,menu_id,order_date)
VALUES
(
(SELECT MAX(id) FROM person_order) + 1,
(SELECT id FROM person WHERE person.name = 'Denis'),
(SELECT id FROM menu WHERE menu.pizza_name = 'Sicilian pizza'),
'2022-02-24'
),
(
(SELECT MAX(id) FROM person_order) + 2,
(SELECT id FROM person WHERE person.name = 'Irina'),
(SELECT id FROM menu WHERE menu.pizza_name = 'Sicilian pizza'),
'2022-02-24'
);

SELECT count(*) = 2 AS CHECK
 FROM person_order
 WHERE order_date = '2022-02-24'
   AND person_id IN (6,4)
   AND menu_id =
     (SELECT id
     FROM menu
     WHERE pizza_name = 'Sicilian pizza');