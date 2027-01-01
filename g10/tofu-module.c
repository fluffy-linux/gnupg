/* tofu-module.c - The TOFU trust model, if it is installed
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
 */

/* The TOFU trust model keeps its data with SQLite, which nothing else in
 * gpg uses: tofu.c is a library of its own (see ../common/module.h), and
 * its functions are called from here.  */

#include <config.h>
#include <stdio.h>
#include <unistd.h>

#include "gpg.h"
#include "options.h"
#include "trustdb.h"
#include "../common/util.h"
#include "../common/module.h"
#include "tofu.h"


GNUPG_MODULE_NOTE ("tofu", "The TOFU trust model", "libgnupg-tofu.so");


static const struct tofu_functions_s *functions;

/* Return the functions of tofu.c, or NULL if they are not installed,
 * which is logged as an error, once.  */
static const struct tofu_functions_s *
tofu (void)
{
  static int logged;

  if (!functions && !logged)
    {
      functions = gnupg_load_module ("libgnupg-tofu.so",
                                     "gnupg_tofu_functions",
                                     "The TOFU trust model");
      logged = !functions;
    }
  return functions;
}


const char *
tofu_policy_str (enum tofu_policy policy)
{
  return tofu ()? tofu ()->policy_str (policy) : "???";
}


gpg_error_t
tofu_register_signature (ctrl_t ctrl, PKT_public_key *pk,
                         strlist_t user_id_list, const byte *sigs_digest,
                         int sigs_digest_len, time_t sig_time,
                         const char *origin)
{
  if (!tofu ())
    return gpg_error (GPG_ERR_NOT_IMPLEMENTED);
  return tofu ()->register_signature (ctrl, pk, user_id_list, sigs_digest,
                                      sigs_digest_len, sig_time, origin);
}


gpg_error_t
tofu_register_encryption (ctrl_t ctrl, PKT_public_key *pk,
                          strlist_t user_id_list, int may_ask)
{
  if (!tofu ())
    return gpg_error (GPG_ERR_NOT_IMPLEMENTED);
  return tofu ()->register_encryption (ctrl, pk, user_id_list, may_ask);
}


/* Combine a trust level returned from the TOFU trust model with a
   trust level returned by the PGP trust model.  This is primarily of
   interest when the trust model is tofu+pgp (TM_TOFU_PGP).

   This function ors together the upper bits (the values not covered
   by TRUST_MASK, i.e., TRUST_FLAG_REVOKED, etc.).  */
int
tofu_wot_trust_combine (int tofu_base, int wot_base)
{
  int tofu = tofu_base & TRUST_MASK;
  int wot = wot_base & TRUST_MASK;
  int upper = (tofu_base & ~TRUST_MASK) | (wot_base & ~TRUST_MASK);

  log_assert (tofu == TRUST_UNKNOWN
              || tofu == TRUST_EXPIRED
              || tofu == TRUST_UNDEFINED
              || tofu == TRUST_NEVER
              || tofu == TRUST_MARGINAL
              || tofu == TRUST_FULLY
              || tofu == TRUST_ULTIMATE);
  log_assert (wot == TRUST_UNKNOWN
              || wot == TRUST_EXPIRED
              || wot == TRUST_UNDEFINED
              || wot == TRUST_NEVER
              || wot == TRUST_MARGINAL
              || wot == TRUST_FULLY
              || wot == TRUST_ULTIMATE);

  /* We first consider negative trust policies.  These trump positive
     trust policies.  */
  if (tofu == TRUST_NEVER || wot == TRUST_NEVER)
    /* TRUST_NEVER trumps everything else.  */
    return upper | TRUST_NEVER;
  if (tofu == TRUST_EXPIRED || wot == TRUST_EXPIRED)
    /* TRUST_EXPIRED trumps everything but TRUST_NEVER.  */
    return upper | TRUST_EXPIRED;

  /* Now we only have positive or neutral trust policies.  We take
     the max.  */
  if (tofu == TRUST_ULTIMATE)
    return upper | TRUST_ULTIMATE | TRUST_FLAG_TOFU_BASED;
  if (wot == TRUST_ULTIMATE)
    return upper | TRUST_ULTIMATE;

  if (tofu == TRUST_FULLY)
    return upper | TRUST_FULLY | TRUST_FLAG_TOFU_BASED;
  if (wot == TRUST_FULLY)
    return upper | TRUST_FULLY;

  if (tofu == TRUST_MARGINAL)
    return upper | TRUST_MARGINAL | TRUST_FLAG_TOFU_BASED;
  if (wot == TRUST_MARGINAL)
    return upper | TRUST_MARGINAL;

  if (tofu == TRUST_UNDEFINED)
    return upper | TRUST_UNDEFINED | TRUST_FLAG_TOFU_BASED;
  if (wot == TRUST_UNDEFINED)
    return upper | TRUST_UNDEFINED;

  return upper | TRUST_UNKNOWN;
}


gpg_error_t
tofu_write_tfs_record (ctrl_t ctrl, estream_t fp,
                       PKT_public_key *pk, const char *user_id)
{
  if (!tofu ())
    return gpg_error (GPG_ERR_NOT_IMPLEMENTED);
  return tofu ()->write_tfs_record (ctrl, fp, pk, user_id);
}


int
tofu_get_validity (ctrl_t ctrl, PKT_public_key *pk, strlist_t user_id_list,
                   int may_ask)
{
  if (!tofu ())
    return TRUST_UNDEFINED;
  return tofu ()->get_validity (ctrl, pk, user_id_list, may_ask);
}


gpg_error_t
tofu_set_policy (ctrl_t ctrl, kbnode_t kb, enum tofu_policy policy)
{
  if (!tofu ())
    return gpg_error (GPG_ERR_NOT_IMPLEMENTED);
  return tofu ()->set_policy (ctrl, kb, policy);
}


gpg_error_t
tofu_get_policy (ctrl_t ctrl, PKT_public_key *pk, PKT_user_id *user_id,
                 enum tofu_policy *policy)
{
  if (!tofu ())
    return gpg_error (GPG_ERR_NOT_IMPLEMENTED);
  return tofu ()->get_policy (ctrl, pk, user_id, policy);
}


/* The functions from here on are called whatever the trust model.  As
 * long as there is no database open they have no use for the library.  */

void
tofu_begin_batch_update (ctrl_t ctrl)
{
  ctrl->tofu.batch_updated_wanted ++;
}


void
tofu_end_batch_update (ctrl_t ctrl)
{
  if (ctrl->tofu.dbs)
    tofu ()->end_batch_update (ctrl);
  else
    ctrl->tofu.batch_updated_wanted --;
}


void
tofu_closedbs (ctrl_t ctrl)
{
  if (ctrl->tofu.dbs)
    tofu ()->closedbs (ctrl);
}


/* The library would make a database here if there is none.  One that is
 * there is no sign that TOFU is used: GnuPG makes one elsewhere for
 * everybody.  */
gpg_error_t
tofu_notice_key_changed (ctrl_t ctrl, kbnode_t kb)
{
  if (!ctrl->tofu.dbs)
    {
      char *filename = make_filename (gnupg_homedir (), "tofu.db", NULL);
      int missing = gnupg_access (filename, F_OK);

      xfree (filename);
      if (missing)
        return 0;
    }

  if (!functions)
    functions = gnupg_load_module ("libgnupg-tofu.so", "gnupg_tofu_functions",
                                   NULL);
  if (!functions)
    {
      if (opt.verbose)
        log_info ("the key's TOFU data is not updated\n");
      return 0;
    }
  return functions->notice_key_changed (ctrl, kb);
}
