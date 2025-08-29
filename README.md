# Command Line Shell for Windows
Basic operating system shell designed for Operating Systems (COSC439)

## Features
- **Change Directory (`cd`)**: Navigate the file system with ease.
- **Clear Screen (`clr`)**: Quickly clear the terminal for better visibility.
- **List Directory (`dir`)**: List the contents of a directory.
- **Display Help (`help`)**: Access a built-in user manual.
- **Pause Operation (`pause`)**: Pause execution and wait for user input.
- **Quit Shell (`quit`)**: Exit the shell safely.
- **Modify File Permissions (`chmod`)**: Change file permissions with custom flags.
- **Change File Ownership (`chown`)**: Alter the ownership and group of a file or directory.


## Features Breakdown

### 1. Change Directory (`cd`)
   - Navigate between directories with ease.
   - Update the environment variable `PWD` to reflect the current working directory.

### 2. Clear Screen (`clr`)
   - Clears the console for better readability using `system("cls")`.

### 3. List Directory (`dir`)
   - View all files in a specified directory using `FindFirstFileA` and `FindNextFileA` for a simple directory listing.

### 4. Display Help (`help`)
   - View detailed instructions on how to use the shell with an interactive help file. This file is loaded directly from the directory containing the executable.

### 5. Pause Operation (`pause`)
   - Pauses execution, waiting for the user to press the Enter key before proceeding.

### 6. Quit Shell (`quit`)
   - Exit the shell cleanly.

### 7. Modify File Permissions (`chmod`)
   - Modify a file's attributes to add or remove read-only access. Supports flags like:
     - `r` (read-only)
     - `w` (write)
   - Allows users to manage file accessibility directly from the shell.

### 8. Change File Ownership (`chown`)
   - Alter the owner and group of a file or directory.
   - Uses Windows API functions like `SetSecurityDescriptorOwner` and `SetSecurityDescriptorGroup` to update file ownership and group.
