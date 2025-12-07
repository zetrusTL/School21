SELECT p1.name AS person_name1,
p2.name AS person_name2,
p1.address AS common_address
FROM person p1
JOIN person p2 ON p1.id != p2.id AND p1.name < p2.name
WHERE p1.address=p2.address AND p1.name != p2.name
ORDER BY 1,2,3;