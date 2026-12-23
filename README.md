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
Run idb command: `idb -s <command>` <br>
Put the command in single quotes, e.g.: <br>
`idb -c 'db db.idb; read s stringVariable;'`
## idb shell (idbsh)
### Data types
There is 4 data types in idb: 
```
s - String - "Hello, world!"
i - Integer - 42
b - Boolean - true/false/1/0
f - Float - 17.24
```
### Script commands
`db <path.idb>` - Select the active database <br>
`add <type> <name> <value>` - Append new variable to active db <br>
`set <type> <name> <value>` - Update an existing variable value <br>
`read <type> <name>` - Read the value of a variable then send to stdout <br>
`del <name>` - Delete a variable <br>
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