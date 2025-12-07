INSERT INTO person_order(id, person_id, menu_id, order_date)
SELECT
    (SELECT COALESCE(MAX(id), 0) FROM person_order) + row_number() OVER (),
    person.id,
    (SELECT id FROM menu WHERE pizza_name = 'Greek pizza'),
    '2022-02-25'
FROM person;
SELECT * FROM person_order;