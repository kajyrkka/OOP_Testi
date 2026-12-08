#!/bin/bash
# Kurssirepon käyttöönotto (Mac / Linux). Aja kerran kloonauksen jälkeen:
#     bash setup-mac.sh
# Tekee: origin -> upstream (opettajan repo), origin = oma GitHub-repo, git-asetukset, push.
# Toisella koneella (oman repon klooni): lisää opettajan repon upstreamiksi.

TEACHER_REPO="t33bu/oop_tehtavat"
DEFAULT_REPO_NAME="oop_tehtavat"

cd "$(dirname "$0")" || exit 1

fail() { echo; echo "VIRHE: $1"; exit 1; }

# Plain "git pull" fetches from the teacher (upstream), plain "git push" goes to own repo (origin).
configure_pull_push() {
    git config branch.main.remote upstream
    git config branch.main.merge refs/heads/main
    git config remote.pushDefault origin
    git config pull.rebase false
    # No editor pops up for the merge message: "git pull" works without --no-edit.
    # (Side effect: "git commit" without -m aborts; use -m or Qt Creator.)
    git config core.editor true
}

done_message() {
    echo
    echo "Valmis! Etärepot:"
    git remote -v
    echo
    echo "Jatkossa:"
    echo "    git pull              hakee uudet tehtävät opettajan reposta"
    echo "    git push              lähettää työsi omaan repoosi"
}

command -v git >/dev/null 2>&1 || fail "git puuttuu. Asenna se ensin (Macissa: xcode-select --install)."
git rev-parse --git-dir >/dev/null 2>&1 || fail "Tämä kansio ei ole git-repo. Kloonaa ensin: git clone https://github.com/$TEACHER_REPO.git"

origin_url=$(git config --get remote.origin.url)
upstream_url=$(git config --get remote.upstream.url)

# Already done?
if [ -n "$upstream_url" ] && [ -n "$origin_url" ]; then
    configure_pull_push
    echo "Repo on jo otettu käyttöön:"
    git remote -v
    echo
    echo "Uudet tehtävät: git pull    Oma työ GitHubiin: git push"
    exit 0
fi

# 1. Teacher's repo becomes "upstream".
own_clone=""
if [ -z "$upstream_url" ]; then
    [ -n "$origin_url" ] || fail "Kansiolla ei ole etärepoa. Kloonaa https://github.com/$TEACHER_REPO.git ja aja skripti siinä kansiossa."
    # GitHub URLs ignore case, so compare in lower case.
    origin_lower=$(printf '%s' "$origin_url" | tr '[:upper:]' '[:lower:]')
    case "$origin_lower" in
        *"$TEACHER_REPO"*)
            git remote rename origin upstream || fail "origin -> upstream epäonnistui." ;;
        *)
            # Normally the student's own repo, cloned on a second computer: keep it as origin.
            git remote add upstream "https://github.com/$TEACHER_REPO.git" || fail "upstream-etärepon lisääminen epäonnistui."
            own_clone=1 ;;
    esac
fi
echo "OK: opettajan repo = upstream"

# 2. Name and e-mail for commits, if not set yet.
if [ -z "$(git config user.name)" ]; then
    read -r -p "Nimesi (esim. Etunimi Sukunimi): " name
    [ -n "$name" ] || fail "Nimi puuttuu."
    git config --global user.name "$name"
fi
if [ -z "$(git config user.email)" ]; then
    read -r -p "Sähköpostisi: " email
    [ -n "$email" ] || fail "Sähköposti puuttuu."
    git config --global user.email "$email"
fi
echo "OK: git-käyttäjä = $(git config user.name) <$(git config user.email)>"

# Second computer: own repo is already origin, nothing to push.
if [ -n "$own_clone" ]; then
    configure_pull_push
    echo "OK: oma repo = origin"
    done_message
    exit 0
fi

# 3. Own repo becomes "origin".
read -r -p "GitHub-tunnuksesi: " user
user=$(printf '%s' "$user" | tr -d '[:space:]@')
[ -n "$user" ] || fail "GitHub-tunnus puuttuu."
case "$user" in
    *[!A-Za-z0-9-]*) fail "GitHub-tunnuksessa saa olla vain kirjaimia, numeroita ja viivoja. Anna pelkkä tunnus, ei repon osoitetta." ;;
esac
read -r -p "Oman repon nimi [$DEFAULT_REPO_NAME]: " repo
repo=$(printf '%s' "$repo" | tr -d '[:space:]')
repo="${repo%.git}"
[ -n "$repo" ] || repo="$DEFAULT_REPO_NAME"
case "$repo" in
    *[!A-Za-z0-9._-]*) fail "Repon nimessä saa olla vain kirjaimia, numeroita sekä merkkejä . _ -" ;;
esac
url="https://github.com/$user/$repo.git"

git remote add origin "$url" || fail "origin-etärepon lisääminen epäonnistui."

# 4. First push.
echo
echo "Lähetetään koodi repoon $url ..."
echo "(Git saattaa pyytää kirjautumaan GitHubiin.)"
if ! git push origin main; then
    git remote remove origin
    echo
    echo "VIRHE: push epäonnistui. Tarkista:"
    echo "  - Onko repo https://github.com/$user/$repo luotu GitHubissa ja kirjoititko tunnuksen oikein?"
    echo "  - Onko repo täysin tyhjä (ei README-, .gitignore- tai license-tiedostoa)?"
    echo "  - Kirjauduitko oikealla GitHub-tunnuksella?"
    echo "  - Kysyttiinkö salasanaa? GitHub ei hyväksy tavallista salasanaa: asenna kirjautumisapuri"
    echo "    (README, kohta 1.4: git-credential-manager tai gh auth login)."
    echo "Korjaa ja aja skripti uudelleen: bash setup-mac.sh"
    exit 1
fi

configure_pull_push
done_message
