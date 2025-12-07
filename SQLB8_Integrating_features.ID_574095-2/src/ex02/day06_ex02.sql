SELECT
    p.name AS name,
    m.pizza_name,
    m.price,
    m.price * (1 - pd.discount/100) AS discount_price,
    pz.name AS pizzeria_name
FROM menu m
JOIN pizzeria pz ON m.pizzeria_id = pz.id
JOIN person_order po ON po.menu_id = m.id
JOIN person p ON po.person_id = p.id
JOIN person_discounts pd ON pd.person_id = p.id AND pd.pizzeria_id = pz.id
ORDER BY 1, 2;

