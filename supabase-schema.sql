-- Supabase database schema for the project (PostgreSQL).
-- Reference snapshot of the live schema: public.tasks, public.expenses, public.person_txns.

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
