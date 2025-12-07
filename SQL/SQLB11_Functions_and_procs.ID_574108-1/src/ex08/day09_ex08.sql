CREATE OR REPLACE FUNCTION fnc_fibonacci(pstop integer DEFAULT 10)
RETURNS TABLE(fib_number integer) AS $$
DECLARE
    a integer := 0;
    b integer := 1;
    temp integer;
BEGIN
    IF a < pstop THEN
        fib_number := a;
        RETURN NEXT;
    END IF;

    IF b < pstop THEN
        fib_number := b;
        RETURN NEXT;
    END IF;

    WHILE a + b < pstop LOOP
        temp := a + b;
        fib_number := temp;
        RETURN NEXT;
        a := b;
        b := temp;
    END LOOP;

    RETURN;
END;
$$ LANGUAGE plpgsql;

select * from fnc_fibonacci(100);
select * from fnc_fibonacci(20);
