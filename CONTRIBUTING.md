# GitLab Workflow

## Initial Setup

```bash
git clone git@gitlab.binets.fr:abdullah-alperen.sen/en-passant.git
cd en-passant
git config user.email "name.surname@polytechnique.edu"
git config user.name "Name SURNAME"
```

## Branch Structure

|               |                               |
| :---:         | :---:                         |
| `main`          | stable releases               |
| `feature/xxx`   | work-in-progress features     |
| `bugfix/xxx`    | bug fixes and small changes   |

## Working on a Feature

### Start Work (Sync and Create Branch)

```bash
git switch main
git pull
git switch -c branch-name
git push -u origin branch-name
```

### Make Changes

```bash
# Do your work.
git status
git add file1 file2
git commit -m "Your message."
```

### Merge to `main` (When Stable)

```bash
git switch main
git pull
git switch branch-name
git rebase main
git push
```

Then create a merge request on GitLab:

Merge Requests → New Merge Request → `branch-name` into `main`

### Clean Up

```bash
git switch main
git branch -d branch-name
```
