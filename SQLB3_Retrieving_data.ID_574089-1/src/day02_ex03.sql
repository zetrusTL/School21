WITH all_dates AS (
   SELECT generate_series('2022-01-01'::date, '2022-01-10'::date, '1 day')
    AS date_column
)

SELECT date_column::date AS missing_date
FROM all_dates
LEFT JOIN person_visits ON all_dates.date_column = person_visits.visit_date 
        AND (person_visits.person_id = 1 OR person_visits.person_id = 2)
WHERE person_visits.visit_date IS NULL
ORDER BY missing_date;