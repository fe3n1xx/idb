<p align="center">
  <img src="logo.png" alt="IDB Terminal Banner" width="500">
</p>

# idb
idb is a database platform
## Install idb (Unix w/ git, cmake, g++/clang++)
```
git clone https://github.com/fe3n1xx/idb.git && cd idb && chmod +x install.sh && ./install.sh
```
## idb application
Run idb shell file (`.idbsh`): `idb -s <file>` <br>
Run idb command: `idb -c <command>` <br>
Put the command in single quotes, e.g.: <br>
`idb -c 'db db.idb; read s stringVariable;'`
## idb shell (idbsh)
### Data types
There is 5 data types in idb: 
```
s - String - "Hello, world!"
i - Integer - 42
b - Boolean - true/false/1/0
f - Float - 17.24
a - Array - []
```
> ARRAYS:
> To create an array in idb use `a` then the array type, e.g.
> `a s stringarray ["hi", "bye"]` isa string array
> Array indexes are 1based not 0based
### Script commands
`db <path.idb>` - Select the active database <br>
`add <type> <name> <value>` - Append new variable to active db <br>
`set <type> <name> <value>` - Update an existing variable value <br>
`read <type> <name>` - Read the value of a variable then send to stdout <br>
`del <name>` - Delete a variable <br>
`findv <value>` - Finds variables matching a value <br>
`findn <name>` - Finds variables whose name includes a substring <br>
`auth <password>` - Authorise add/set/del in an idbn script <br>
`exit` - Exit the program <br>
`//` - Comment <br>
Example idbsh script:
```
// Select database
db app/db.idb;

// Add entries
add s username "nm";
add i level 17;
add b active true;
add f version 1.5;

// Update and read
set i level 18;
read s username;
read i level;

// Remove entry and exit
del active;
exit;
```
## idb network (idbn)
There are 2 idbn commands: `idb -n` and `idb -r` <br>
`idb -n` starts an idb server locally <br>
`idb -r` sends a request to an idb server <br>
### syntax
`idb -n <db> <password> [log] [port]` - log and port ar optional, e.g. `idb -n db.idb passwd true 6380` - The default port is 6380 <br>
`idb -r <ip[:port]> [-s <file.idbsh> | <request>]` e.g. `idb -r localhost:6380 'auth passwd; add a i dg [22,45,7];'

## Setting up the development environment on Windows (WSL 2)
IDB uses POSIX networking APIs. On Windows, IDB can be built
and run using Windows Subsystem for Linux (WSL 2).
### Install WSL
Run the following command in PowerShell:

```powershell
wsl --install -d Ubuntu
```

Restart Windows if required, then launch Ubuntu.
### Install dependencies
```bash
sudo apt update
sudo apt install build-essential cmake git libssl-dev
```
### Clone and build
```bash
cd ~
git clone https://github.com/fe3n1xx/idb.git
cd idb
cmake -S . -B build
cmake --build build --parallel
```
The executable will be available at `build/idb`.

