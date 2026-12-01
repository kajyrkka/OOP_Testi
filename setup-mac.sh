#!/bin/bash
# Kurssirepon käyttöönotto (Mac / Linux). Aja kerran kloonauksen jälkeen:
#     bash setup-mac.sh
# Tekee: origin -> upstream (opettajan repo), origin = oma GitHub-repo, git-asetukset, push.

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
    echo "Uudet tehtävät: git pull --no-edit    Oma työ GitHubiin: git push"
    exit 0
fi

# 1. Teacher's repo becomes "upstream".
if [ -z "$upstream_url" ]; then
    case "$origin_url" in
        *"$TEACHER_REPO"*) git remote rename origin upstream || fail "origin -> upstream epäonnistui." ;;
        *) fail "origin ei ole opettajan repo ($origin_url). Kloonaa https://github.com/$TEACHER_REPO.git ja aja skripti siinä kansiossa." ;;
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

# 3. Own repo becomes "origin".
read -r -p "GitHub-tunnuksesi: " user
user=$(echo "$user" | tr -d '[:space:]@')
[ -n "$user" ] || fail "GitHub-tunnus puuttuu."
read -r -p "Oman repon nimi [$DEFAULT_REPO_NAME]: " repo
repo=$(echo "$repo" | tr -d '[:space:]')
[ -n "$repo" ] || repo="$DEFAULT_REPO_NAME"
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

echo
echo "Valmis! Etärepot:"
git remote -v
echo
echo "Jatkossa:"
echo "    git pull --no-edit    hakee uudet tehtävät opettajan reposta"
echo "    git push              lähettää työsi omaan repoosi"
