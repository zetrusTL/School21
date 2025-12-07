SELECT p.address,
       ROUND(MAX(p.age) - MIN(p.age)::decimal / MAX(p.age), 2) AS formula,
       ROUND(AVG(p.age), 2) AS average,
       (MAX(p.age) - MIN(p.age) / MAX(p.age)) > AVG(p.age) AS comparison
FROM person p
GROUP BY address
ORDER BY 1;