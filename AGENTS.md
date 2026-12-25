# AGENTS.md

## Stack
- Vanilla HTML/CSS/JS, no build step
- Supabase JS v2 (CDN): Auth, Postgres, RLS

## Files
- `index.html`: main app
- `admin.html`: admin panel, uses the `public.admin` SQL function
- `supabase-schema.sql`: reference copy of the DB schema

## Database
- `expenses`: id (uuid), user_id, title, category (nullable), amount, date, created_at
- `person_txns`: id (bigint), user_id, person, type (lent | borrowed | got_back | paid_back), amount, date, note, category (nullable)
- `trips`: id (bigint), user_id, name, members (text[]), created_at
- `trip_entries`: id (bigint), user_id, trip_id, kind (expense | settlement), title, amount, paid_by, split_among (text[]), date, category (nullable), created_at
- `tasks`: legacy, unused

## Rules
- Small targeted edits. No full rewrites or unrelated changes.
- Don't paste code in replies. Say what changed, in 2-3 lines.
- Only the Supabase URL and publishable key may appear in client code.
- Every user table needs RLS limiting rows to `auth.uid()`.
- Render user text with `textContent`, never `innerHTML`.
- Empty `.status` lines inside `.panel` take no space. Clear a form's status message when the user closes that form.
- Add forms stay open after a successful save. Edits and adds started from a person or member popup close the form.
- Don't run or suggest destructive SQL without asking first.
- A new user-owned table must also be added to the admin delete action.
- If the schema changes, update `supabase-schema.sql` and this file.
- Say what you tested and what you didn't.

## Done
- Auth: log in, sign up, log out, Enter to log in
- Expenses: add, edit, delete, total, optional category with custom suggestions
- People: add, edit, delete, notes, balances, history modal, suggestions, to receive/to pay, search/filter, settle up, share reminder, optional category
- Trips: list/create/edit/delete, members chips, expenses (integer paise split), per-member balances, suggested settlements, history edit/delete
- Admin: create, list, set password, delete
- Dark responsive UI, custom scrollbars

## Next
1. Verify RLS and policies on all tables
2. Make `supabase-schema.sql` complete and runnable, with policies, indexes and the admin function
3. Remove unused `.vscode/` and `supabase/functions/`; decide on `tasks`

## Git branch
- All work happens on the `redesign-ledger` branch.
- Before editing, run `git branch --show-current`. If it isn't redesign-ledger, run `git switch redesign-ledger`. If switching fails, stop and ask me.
- Never commit to, merge into or push `main` or `saved/sync-ui` unless I ask.
- Push only to `origin redesign-ledger`.
