/* common-defs.h - Private declarations for common/
 * Copyright (C) 2006 Free Software Foundation, Inc.
 *
 * This file is part of GnuPG.
 *
 * This file is free software; you can redistribute it and/or modify
 * it under the terms of either
 *
 *   - the GNU Lesser General Public License as published by the Free
 *     Software Foundation; either version 3 of the License, or (at
 *     your option) any later version.
 *
 * or
 *
 *   - the GNU General Public License as published by the Free
 *     Software Foundation; either version 2 of the License, or (at
 *     your option) any later version.
 *
 * or both in parallel, as here.
 *
 * This file is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see <https://www.gnu.org/licenses/>.
 */

#ifndef GNUPG_COMMON_COMMON_DEFS_H
#define GNUPG_COMMON_COMMON_DEFS_H


/* Dummy replacement for getenv.  */
#ifndef HAVE_GETENV
#define getenv(a)  (NULL)
#endif


/*-- gpgrlhelp.c --*/
/* What ttyio.c has of readline, by the library that gpgrlhelp.c makes.  */
struct gnupg_rl_hooks_s
{
  void (*init_stream) (FILE *);
  void (*set_completer) (rl_completion_func_t *);
  void (*inhibit_completion) (int);
  char **(*completion_matches) (const char *,
                                char *(*generator) (const char *, int));
  const char *(*line_buffer) (void);
  void (*cleanup_after_signal) (void);
  char *(*readline) (const char *);
  void (*add_history) (const char *);
  int (*rw_history) (const char *, int, int);
};



#endif /*GNUPG_COMMON_COMMON_DEFS_H*/
