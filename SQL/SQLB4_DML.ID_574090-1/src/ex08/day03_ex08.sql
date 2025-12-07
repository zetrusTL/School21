INSERT INTO menu(id, pizzeria_id, pizza_name, price)
VALUES
((SELECT MAX(id) FROM menu) + 1,
(SELECT id FROM pizzeria WHERE pizzeria.name='Dominos'),
'Sicilian pizza',900);

SELECT count(*) = 1 AS CHECK
 FROM menu
 WHERE id = 20
   AND pizzeria_id = 2
   AND pizza_name = 'Sicilian pizza'
   AND price = 900;