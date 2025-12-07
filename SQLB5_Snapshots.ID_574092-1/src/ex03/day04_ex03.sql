SELECT generated_date::DATE AS missing_date 
FROM v_generated_dates
LEFT JOIN person_visits ON generated_date = visit_date
WHERE visit_date IS NULL
ORDER BY 1;