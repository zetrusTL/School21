CREATE OR REPLACE FUNCTION fnc_person_visits_and_eats_on_date (pperson varchar default 'Dmitriy',
                                                                pprice numeric default 500,
                                                                pdate date default '2022-01-08')
RETURNS TABLE (name varchar) AS $$
BEGIN
    RETURN QUERY
    SELECT DISTINCT pz.name
    FROM pizzeria pz
    JOIN person_visits pv ON pv.pizzeria_id = pz.id
    JOIN menu m ON m.pizzeria_id = pz.id
    JOIN person p ON pv.person_id = p.id
    WHERE p.name = pperson AND price < pprice AND visit_date = pdate;
END;
$$ LANGUAGE plpgsql;

select *
from fnc_person_visits_and_eats_on_date(pprice := 800);

select *
from fnc_person_visits_and_eats_on_date(pperson := 'Anna',pprice := 1300,pdate := '2022-01-01');
