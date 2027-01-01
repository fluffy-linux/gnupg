/* module.h - Code that wants an optional library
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
#ifndef GNUPG_COMMON_MODULE_H
#define GNUPG_COMMON_MODULE_H

/* The code that alone uses an optional library is a library of its own,
 * which links that one, is opened when it is wanted, and needn't be
 * installed.  GNUPG_MODULE_NOTE tells whoever reads a file's dependencies:
 * https://uapi-group.org/specifications/specs/elf_dlopen_metadata/  */
#define GNUPG_MODULE_NOTE_(json)                                        \
  __attribute__ ((used, section (".note.dlopen"), aligned (4)))         \
  static const struct {                                                 \
    unsigned int namesize, descsize, type;                              \
    char name[4];                                                       \
    char desc[sizeof json];                                             \
  } gnupg_module_note = { 4, sizeof json, 0x407c0c0a, "FDO", json }
#define GNUPG_MODULE_NOTE(feature,description,soname)                   \
  GNUPG_MODULE_NOTE_ ("[{\"feature\":\"" feature "\","                  \
                      "\"description\":\"" description "\","            \
                      "\"priority\":\"suggested\","                     \
                      "\"soname\":[\"" soname "\"]}]")

/* Open the library SONAME, for good, and return the address of SYMBOL
 * in it.  NULL if that can't be, which is logged as an error, FEATURE
 * not being available, if FEATURE is not NULL.  */
const void *gnupg_load_module (const char *soname, const char *symbol,
                               const char *feature);

#endif /*GNUPG_COMMON_MODULE_H*/
