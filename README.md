k# Multi-Container Runtime (OS Project)

A simple container runtime built in C that demonstrates core Operating System concepts like process creation, isolation, and supervision.

---

## What this project does

- Creates multiple containers using fork()
- Runs programs inside containers using execvp()
- Isolates each container using chroot()
- Tracks container metadata (PID, state)
- Runs containers concurrently
- Prevents zombie processes using waitpid()

---

## Project Structure

container_runtime/
├── rootfs-alpha/
├── rootfs-beta/
├── rootfs-gamma/
├── src/
│   └── supervisor.c
├── test_program.c
├── README.md

---

## Setup (after cloning)

gcc test_program.c -o test_program

mkdir -p rootfs-alpha/bin rootfs-beta/bin rootfs-gamma/bin

cp test_program rootfs-alpha/
cp test_program rootfs-beta/
cp test_program rootfs-gamma/

---

## Run

gcc src/supervisor.c -o supervisor
sudo ./supervisor

---

## What I have implemented (Samarth)

- Core supervisor process
- Multi-container execution using fork()
- Program execution using execvp()
- Filesystem isolation using chroot()
- Metadata tracking for each container
- Proper process cleanup using waitpid()

---

## What is left (Next steps)

- Restart containers if they crash
- Add signal handling (Ctrl+C to stop all containers)
- Improve logging and monitoring
- Add better control over container lifecycle

---

## Notes

- Works best on Linux / WSL (Windows users should use WSL)
- On macOS, /proc mounting is skipped due to OS limitations
