# Removing Stats Bar

How to stop the bar, remove the Media icon and delete the files, and what to do if icons you do not
recognize appear.

| I want to | Do this |
|---|---|
| Hide the bar for a while | Settings page → **Whole bar: OFF** |
| Stop Stats Bar | Restart the console |
| Remove the Media icon | **Home → Media**, highlight **Stats Bar**, **Options → Delete** |
| Delete the ELF | Delete `statsbar.elf` from where you put it |
| Deal with an unknown icon | **Do not delete it yet**: see [Unknown icons](#unknown-icons) |

## Remove everything

Follow the steps in this order. Skip any that do not apply to you.

### 1. Stop it from starting again

If you added `statsbar.elf` to an autoload list or startup script, remove it there. If you load it by
hand, there is nothing to change.

### 2. Stop the bar

Restart the console (a full restart, not rest mode). Stats Bar runs until then. Hiding the whole
bar on the settings page only hides it: the payload keeps running.

### 3. Remove the Media icon

Only if you added it.

1. Go to **Home → Media**.
2. Highlight **Stats Bar**.
3. Press the **Options** button and choose **Delete**.

Do this only to the icon named **Stats Bar**. Delete worked for an earlier test icon, made the same
way, on one PS5 with firmware 12.40.

### 4. Delete the ELF

Delete `statsbar.elf` with the same tool you used to add it: your payload manager, FTP, or a computer
if it is on a USB drive.

### 5. Delete leftover files (optional)

These are the files Stats Bar saves on the console. They can be deleted over FTP or with a file
manager after the restart.

| Path | What it is |
|---|---|
| `/data/statsbar_settings.txt` | Your on and off choices (a `.new` copy may sit next to it) |
| `/data/CommonFPS_v1_2_1.log` | Log file. Common FPS and other tools based on it use the same name |
| `/user/app/SBAR00001/` | The icon's folder, if it is still there after step 3 |

Files under `/system_tmp` are cleared by a restart.

Delete **only** the `SBAR00001` folder inside `/user/app`. The other folders there belong to your
games and apps.

We have not checked whether **Delete** in step 3 also removes `/user/app/SBAR00001`. If the folder is
left behind and you keep using Stats Bar, it still believes the icon was added: it will not open the
settings page by itself after a restart. Load `statsbar.elf` a second time to open the page, or
delete the folder.

## Unknown icons

### Why it can happen

On firmware 12.40 the console cannot add just one icon. **Yes, add the icon** makes it rescan its
whole app folder, `/user/app`, so another folder there that had no icon could get one too, for
example one left behind by an app that was only partly removed. On the one 12.40 console where this
was tested, no extra icons appeared.

This only happens if you add the icon. The bar and the settings page work without it.

### Before you add the icon

The confirmation page lists the other folders in the app folder. Take a photo of that list. Seeing
many folders is normal: installed games and apps have folders there.

To see the list again later, choose **Add Media icon** (or **Add it again**) on the settings page,
look at the list, then choose **No, go back**.

### If an icon you do not recognize appears

1. **Do not delete it yet, and do not open it.** Deleting an icon can remove that app's files.
2. Find out what it belongs to. Each folder in `/user/app` is named after a title ID. `SBAR00001` is
   Stats Bar. `PPSA` and `CUSA` IDs normally belong to PS5 and PS4 titles. Homebrew apps use other
   IDs.
3. Look inside the folder over FTP. If it has a `sce_sys/param.json` file, that file contains the
   app's name. You can also search for the title ID online.
4. If you recognize it and want to keep it, there is nothing more to do.
5. If you recognize it and want it gone, first copy its folder to a computer if it holds anything you
   care about, then use **Options → Delete**.
6. If you cannot identify it, leave it where it is and
   [open an issue](https://github.com/alexo-cyber/ps5-statsbar-overlay/issues) with the folder name
   or a photo of the icon. Do not post serial numbers or account names.

## Something else

If the console shows an error after adding the icon, note the code on screen. The log file listed
above also records it, in lines starting with `settings:`.
