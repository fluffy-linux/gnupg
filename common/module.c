/* module.c - Code that wants an optional library
 *
 * This file is part of GnuPG.
 *
 * This file is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2.1 of
 * the License, or (at your option) any later version.
 *
 * This file is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program; if not, see <https://www.gnu.org/licenses/>.
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include <config.h>
#include <dlfcn.h>

#include "util.h"
#include "module.h"


const void *
gnupg_load_module (const char *soname, const char *symbol,
                   const char *feature)
{
  void *handle;
  const void *address = NULL;

  /* RTLD_NOW: it uses functions of the program, and is no use without
   * one of them.  */
  handle = dlopen (soname, RTLD_NOW | RTLD_LOCAL);
  if (handle)
    address = dlsym (handle, symbol);
  if (!address && feature)
    log_error ("%s is not available: %s\n", feature, dlerror ());

  return address;
}
