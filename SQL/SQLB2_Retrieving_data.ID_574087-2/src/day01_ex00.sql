SELECT id AS object_id, pizza_name AS object_name
FROM menu
UNION 
SELECT id object_id,name object_name 
FROM person;