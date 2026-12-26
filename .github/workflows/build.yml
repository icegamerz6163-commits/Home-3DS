name: Build Home 3DS

on:
  push:
  workflow_dispatch:

jobs:
  build:
    runs-on: ubuntu-latest
    container:
      image: devkitpro/devkitarm:latest
    steps:
      - name: Checkout code
        uses: actions/checkout@v4

      - name: Install curl, unzip, and jq
        run: apt-get update && apt-get install -y curl unzip jq

      - name: Download bannertool and makerom
        run: |
          mkdir -p /tmp/3ds-tools
          BT_URL=$(curl -sL https://api.github.com/repos/Steveice10/bannertool/releases/latest | jq -r '.assets[] | select(.name | test("linux|zip"; "i")) | .browser_download_url' | head -n 1)
          MR_URL=$(curl -sL https://api.github.com/repos/3DSGuy/Project_CTR/releases/latest | jq -r '.assets[] | select(.name | test("makerom.*ubuntu.*\\.zip$"; "i")) | .browser_download_url' | head -n 1)
          echo "BT_URL=$BT_URL"
          echo "MR_URL=$MR_URL"
          if [ -n "$BT_URL" ]; then
            curl -fSL "$BT_URL" -o /tmp/3ds-tools/bt.zip && unzip -oq /tmp/3ds-tools/bt.zip -d /tmp/3ds-tools/bt
          fi
          if [ -n "$MR_URL" ]; then
            curl -fSL "$MR_URL" -o /tmp/3ds-tools/mr.zip && unzip -oq /tmp/3ds-tools/mr.zip -d /tmp/3ds-tools/mr
          fi
          find /tmp/3ds-tools -type f \( -name "bannertool" -o -name "makerom" \) -exec chmod +x {} \; -exec cp {} /usr/local/bin/ \;

      - name: Build Homebrew (.3dsx and .smdh)
        run: make

      - name: Package .cia
        run: |
          if command -v makerom >/dev/null 2>&1; then
            if command -v bannertool >/dev/null 2>&1; then
              bannertool makebanner -i "$DEVKITPRO/libctru/default_icon.png" -a "$DEVKITPRO/libctru/default_icon.png" -o Home3DS.bnr || true
            fi
            if [ -f Home3DS.bnr ]; then
              makerom -f cia -o Home3DS.cia -target t -exefslogo -elf Home3DS.elf -icon Home3DS.smdh -banner Home3DS.bnr
            else
              makerom -f cia -o Home3DS.cia -target t -exefslogo -elf Home3DS.elf -icon Home3DS.smdh
            fi
          else
            echo "makerom was not found; skipping .cia"
          fi

      - name: Upload Build Artifacts
        uses: actions/upload-artifact@v4
        with:
          name: Home-3DS-Build
          path: |
            Home3DS.3dsx
            Home3DS.cia
