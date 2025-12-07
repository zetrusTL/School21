SELECT all_dates::date AS missing_date
FROM generate_series('2022-01-01'::date, '2022-01-10'::date, '1 day') AS all_dates
WHERE all_dates::date NOT IN (
    SELECT DISTINCT visit_date 
    FROM person_visits 
    WHERE person_id IN (1, 2)
)
ORDER BY missing_date;