CREATE VIEW v_generated_dates AS
WITH date_table AS (
    SELECT generate_series(
        '2022-01-01'::DATE , '2022-01-31'::DATE, '1 day'::INTERVAL
    ) AS generated_date
)
SELECT generated_date
FROM date_table 
ORDER BY 1;