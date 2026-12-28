# Playing the spike from a USB stick

A greybox test, not the finished game. It has not yet been run with graphics, so the
first start may fail. Nothing is installed on the PC.

## Make the build
1. Actions, "Unreal compile (Linux)", **Run workflow**, tick **publish**, run.
2. It takes about 25 minutes. The download is deleted after 1 day. While it exists, any
   signed-in GitHub user can fetch it.

## Make the USB stick (erases the stick)
1. Download Ubuntu Desktop (LTS) from ubuntu.com and Rufus from rufus.ie.
2. In Rufus, pick the stick and the Ubuntu file, then Start.
3. Restart the PC, open the boot menu (often F12, F9 or Esc) and pick the stick.
4. Choose **Try Ubuntu**. Do **not** choose Install.

## Play, inside Ubuntu
1. Connect to Wi-Fi, sign in to GitHub in Firefox, open the finished run and download
   **RealitySpike-Linux**.
2. Open a terminal and run:
   ```
   cd ~/Downloads
   unzip RealitySpike-Linux.zip
   mkdir game && tar -xzf RealitySpike-Linux.tar.gz -C game
   cd game && ./RealitySpike.sh -log
   ```

| Action | Key |
|---|---|
| Move / look / jump | WASD / mouse / Space |
| Switch reality | R |
| Use the wheel | E |

If it does not start, photograph the last lines in the terminal. Everything in the Ubuntu
session, including the download and your save, is lost when you shut down.
