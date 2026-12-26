-- Supabase database schema for the project (PostgreSQL).
-- Reference snapshot of the live schema: public.tasks, public.expenses, public.person_txns, public.trips, public.trip_entries.

CREATE TABLE public.tasks (
  id uuid NOT NULL DEFAULT gen_random_uuid(),
  user_id uuid NOT NULL,
  title text NOT NULL CHECK (char_length(title) >= 1 AND char_length(title) <= 255),
  completed boolean NOT NULL DEFAULT false,
  created_at timestamp with time zone NOT NULL DEFAULT now(),
  CONSTRAINT tasks_pkey PRIMARY KEY (id),
  CONSTRAINT tasks_user_id_fkey FOREIGN KEY (user_id) REFERENCES auth.users(id)
);

CREATE TABLE public.expenses (
  id uuid NOT NULL DEFAULT gen_random_uuid(),
  user_id uuid NOT NULL,
  title text NOT NULL CHECK (char_length(TRIM(BOTH FROM title)) >= 1 AND char_length(TRIM(BOTH FROM title)) <= 120),
  category text,
  amount numeric NOT NULL CHECK (amount > 0::numeric),
  date date NOT NULL,
  created_at timestamp with time zone NOT NULL DEFAULT now(),
  CONSTRAINT expenses_pkey PRIMARY KEY (id),
  CONSTRAINT expenses_user_id_fkey FOREIGN KEY (user_id) REFERENCES auth.users(id)
);

CREATE TABLE public.person_txns (
  id bigint GENERATED ALWAYS AS IDENTITY NOT NULL,
  user_id uuid NOT NULL DEFAULT auth.uid(),
  person text NOT NULL,
  type text NOT NULL CHECK (type = ANY (ARRAY['lent'::text, 'borrowed'::text, 'got_back'::text, 'paid_back'::text])),
  amount numeric NOT NULL CHECK (amount > 0::numeric),
  date date NOT NULL,
  note text,
  category text,
  CONSTRAINT person_txns_pkey PRIMARY KEY (id),
  CONSTRAINT person_txns_user_id_fkey FOREIGN KEY (user_id) REFERENCES auth.users(id)
);

CREATE TABLE public.trips (
  id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
  user_id uuid NOT NULL DEFAULT auth.uid() REFERENCES auth.users ON DELETE CASCADE,
  name text NOT NULL,
  members text[] NOT NULL,
  created_at timestamp with time zone NOT NULL DEFAULT now()
);

CREATE TABLE public.trip_entries (
  id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
  user_id uuid NOT NULL DEFAULT auth.uid() REFERENCES auth.users ON DELETE CASCADE,
  trip_id bigint NOT NULL REFERENCES public.trips ON DELETE CASCADE,
  kind text NOT NULL CHECK (kind IN ('expense', 'settlement')),
  title text NOT NULL,
  amount numeric(12,2) NOT NULL CHECK (amount > 0),
  paid_by text NOT NULL,
  split_among text[] NOT NULL CHECK (cardinality(split_among) > 0),
  date date NOT NULL,
  category text,
  created_at timestamp with time zone NOT NULL DEFAULT now()
);

ALTER TABLE public.trips ENABLE ROW LEVEL SECURITY;
ALTER TABLE public.trip_entries ENABLE ROW LEVEL SECURITY;

CREATE POLICY "own trips" ON public.trips FOR ALL TO authenticated
  USING (auth.uid() = user_id) WITH CHECK (auth.uid() = user_id);

CREATE POLICY "own trip entries" ON public.trip_entries FOR ALL TO authenticated
  USING (auth.uid() = user_id)
  WITH CHECK (auth.uid() = user_id AND EXISTS
    (SELECT 1 FROM public.trips t WHERE t.id = trip_id AND t.user_id = auth.uid()));

GRANT SELECT, INSERT, UPDATE, DELETE ON public.trips, public.trip_entries TO authenticated;

-- Username accounts map to <username>@users.yourdomain.com (USERNAME_DOMAIN in index.html).
-- Migrating an existing email account to a username requires updating both auth.users
-- and auth.identities so GoTrue keeps the email identity in sync.
BEGIN;
UPDATE auth.users
SET email = 'admin@users.yourdomain.com'
WHERE email = 'admin@gmail.com';

UPDATE auth.identities
SET identity_data = jsonb_set(identity_data, '{email}', '"admin@users.yourdomain.com"')
WHERE provider = 'email'
  AND user_id = (SELECT id FROM auth.users WHERE email = 'admin@users.yourdomain.com');
COMMIT;
