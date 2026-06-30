/***************************************************************************
 *                                  _   _ ____  _
 *  Project                     ___| | | |  _ \| |
 *                             / __| | | | |_) | |
 *                            | (__| |_| |  _ <| |___
 *                             \___|\___/|_| \_\_____|
 *
 * Copyright (C) Daniel Stenberg, <daniel@haxx.se>, et al.
 *
 * This software is licensed as described in the file COPYING, which
 * you should have received as part of this distribution. The terms
 * are also available at https://curl.se/docs/copyright.html.
 *
 * You may opt to use, copy, modify, merge, publish, distribute and/or sell
 * copies of the Software, and permit persons to whom the Software is
 * furnished to do so, under the terms of the COPYING file.
 *
 * This software is distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY
 * KIND, either express or implied.
 *
 * SPDX-License-Identifier: curl
 *
 *###########################################################################*/
#include "unitcheck.h"

static CURLcode test_unit1666(const char *arg)
{
  char buffer[256];
  const char *p;
  int errs[] = {
    0, ENOENT, SOCKEACCES,
#ifdef EPERM
    EPERM,
#endif
#ifdef SOCKEINVAL
    SOCKEINVAL,
#endif
    500, 15000
  };
  int i;
  (void)arg;

  UNITTEST_BEGIN_SIMPLE

  for(i = 0; i < (int)(sizeof(errs)/sizeof(errs[0])); i++) {
    p = curlx_strerror(errs[i], buffer, sizeof(buffer));
    fail_unless(p == buffer, "curlx_strerror should return the buffer");
    fail_if(strchr(buffer, '\n'), "should not contain newline");
    fail_if(strchr(buffer, '\r'), "should not contain carriage return");
    curl_mprintf("err %d: %s\n", errs[i], buffer);
  }

  UNITTEST_END_SIMPLE
}
