BEGIN;

CREATE TABLE IF NOT EXISTS kategorii (
    nomer SERIAL PRIMARY KEY,
    nazvanie TEXT NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS tovary (
    nomer SERIAL PRIMARY KEY,
    nazvanie TEXT NOT NULL,
    tsena NUMERIC(10, 2) NOT NULL CHECK (tsena >= 0),
    kolichestvo INTEGER NOT NULL DEFAULT 0 CHECK (kolichestvo >= 0),
    nomer_kategorii INTEGER NOT NULL REFERENCES kategorii(nomer)
);

CREATE TABLE IF NOT EXISTS postupleniya (
    nomer SERIAL PRIMARY KEY,
    nomer_tovara INTEGER NOT NULL REFERENCES tovary(nomer),
    kolichestvo INTEGER NOT NULL CHECK (kolichestvo > 0)
);

CREATE TABLE IF NOT EXISTS prodazhi (
    nomer SERIAL PRIMARY KEY,
    nomer_tovara INTEGER NOT NULL REFERENCES tovary(nomer),
    kolichestvo INTEGER NOT NULL CHECK (kolichestvo > 0)
);

CREATE TABLE IF NOT EXISTS istoriya_tsen (
    nomer SERIAL PRIMARY KEY,
    nomer_tovara INTEGER NOT NULL REFERENCES tovary(nomer),
    staraya_tsena NUMERIC(10, 2) NOT NULL CHECK (staraya_tsena >= 0),
    novaya_tsena NUMERIC(10, 2) NOT NULL CHECK (novaya_tsena >= 0)
);

-- Обновляем внешние ключи и в уже созданной базе.
ALTER TABLE IF EXISTS postupleniya
    DROP CONSTRAINT IF EXISTS postupleniya_nomer_tovara_fkey,
    ADD CONSTRAINT postupleniya_nomer_tovara_fkey
        FOREIGN KEY (nomer_tovara) REFERENCES tovary(nomer) ON DELETE CASCADE;

ALTER TABLE IF EXISTS prodazhi
    DROP CONSTRAINT IF EXISTS prodazhi_nomer_tovara_fkey,
    ADD CONSTRAINT prodazhi_nomer_tovara_fkey
        FOREIGN KEY (nomer_tovara) REFERENCES tovary(nomer) ON DELETE CASCADE;

ALTER TABLE IF EXISTS istoriya_tsen
    DROP CONSTRAINT IF EXISTS istoriya_tsen_nomer_tovara_fkey,
    ADD CONSTRAINT istoriya_tsen_nomer_tovara_fkey
        FOREIGN KEY (nomer_tovara) REFERENCES tovary(nomer) ON DELETE CASCADE;

ALTER TABLE IF EXISTS public.spisaniya
    DROP CONSTRAINT IF EXISTS spisaniya_nomer_tovara_fkey,
    ADD CONSTRAINT spisaniya_nomer_tovara_fkey
        FOREIGN KEY (nomer_tovara) REFERENCES tovary(nomer) ON DELETE CASCADE;

ALTER TABLE IF EXISTS arhiv.spisaniya
    DROP CONSTRAINT IF EXISTS spisaniya_nomer_tovara_fkey,
    ADD CONSTRAINT spisaniya_nomer_tovara_fkey
        FOREIGN KEY (nomer_tovara) REFERENCES tovary(nomer) ON DELETE CASCADE;

\if :{?app_user}
GRANT UPDATE ON kategorii TO :"app_user";
GRANT DELETE ON tovary TO :"app_user";
GRANT SELECT, INSERT ON istoriya_tsen TO :"app_user";
GRANT USAGE ON SEQUENCE istoriya_tsen_nomer_seq TO :"app_user";
\endif

COMMIT;
