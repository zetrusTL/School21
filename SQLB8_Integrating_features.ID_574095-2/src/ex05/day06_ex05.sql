COMMENT ON TABLE person_discounts IS 'таблица для хранения персональных скидок';
COMMENT ON COLUMN person_discounts.person_id IS 'ID клиента';
COMMENT ON COLUMN person_discounts.pizzeria_id IS 'ID пиццерии';
COMMENT ON COLUMN person_discounts.discount IS 'Размер скидки в процентах';
COMMENT ON COLUMN person_discounts.id IS 'primary key';

--prov

SELECT count(*) = 5 AS check
FROM pg_description
WHERE objoid = 'person_discounts'::regclass