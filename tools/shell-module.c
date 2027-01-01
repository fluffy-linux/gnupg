/* shell-module.c - What runs a shell
 *
 * This file is part of GnuPG.
 *
 * GnuPG is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * GnuPG is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see <https://www.gnu.org/licenses/>.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* This is libgnupg-shell.so, which gpg-connect-agent opens for
 * /definqprog: see ../common/module.h.  */

#include <config.h>
#include <stdio.h>

FILE *gnupg_popen_read (const char *command);

/* Run COMMAND by the shell.  Its output is read from the stream that is
 * returned, which pclose closes.  */
FILE *
gnupg_popen_read (const char *command)
{
  return popen (command, "r");
}
