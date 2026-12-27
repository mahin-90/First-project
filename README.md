<div align="center">

<img src="icons/gpatracker.png" width="140" alt="GPA Tracker logo">

# GPA Tracker

**Know where you stand, and what to do next.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![Qt 6](https://img.shields.io/badge/Qt-6-41CD52?logo=qt&logoColor=white)
![SQLite](https://img.shields.io/badge/SQLite-local-003B57?logo=sqlite)

</div>

---

## 📖 The story
This started as a hobby: I wanted a simple way to track my own CGPA, so I
built a command-line program. That original version is kept in
[`console-version/`](console-version/).

The app you see here is an **AI-assisted rewrite** of it, with a graphical
interface, a dark theme and a local database. The idea is the same, in a
friendlier form.

## ✨ What it does
| | |
|---|---|
| 📊 **Dashboard** | CGPA, completed credits and running semester at a glance |
| 🎯 **Targets** | Marks still needed to pass or get an A+ |
| 💡 **Suggestions** | Which courses to retake or improve, ranked by CGPA gain |
| ✏️ **Marks** | CT average, highest or sum, or a direct total |
| 📚 **Results** | Semester-wise and overall |
| 🛠️ **Admin** | Manage courses and accounts |

## 🔐 Admin access
| | |
|---|---|
| Default password | `admin` |
| Master key | `mahin` |

Forgot the admin password? Open the **Admin** tab, click **Forgot password?**
and enter the master key to set a new one.

> The master key is public, so it doesn't protect against anyone who can
> open the app. Change it in `ui/passworddialog.cpp` before real use.

## 🚀 Run it on Ubuntu
```bash
sudo apt install build-essential cmake qt6-base-dev libqt6sql6-sqlite libgl1-mesa-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/GPATracker
```
For Windows and macOS, download a build from the **Actions** tab
(GitHub sign-in required).

## 🏁 First steps
1. Add your courses in the **Admin** tab.
2. Sign up and sign in.
3. Enter your marks and watch your CGPA.

Your data stays on your own computer.

## 🗂️ Project layout
```
core/              grade and suggestion logic
data/              storage
ui/                windows and dialogs
icons/             app logo
console-version/   where it all began
```