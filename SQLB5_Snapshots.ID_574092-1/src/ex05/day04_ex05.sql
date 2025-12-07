CREATE VIEW v_price_with_discount AS 
SELECT p.name AS person_name, pizza_name, 
m.price AS real_price, 
(m.price - m.price * 0.1)::INT AS discount_price 
FROM person p
JOIN person_order po ON po.person_id = p.id 
JOIN menu m ON po.menu_id = m.id 
ORDER BY 1, 2;

SELECT * FROM v_price_with_discount;