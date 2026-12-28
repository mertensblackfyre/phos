sudo pacman -S --needed qt6-svg
mkdir -p assets/icons
for i in square-pen folder-plus chevrons-down-up; do
  curl -fsSL "https://raw.githubusercontent.com/lucide-icons/lucide/main/icons/$i.svg" -o "assets/icons/$i.svg"
done
