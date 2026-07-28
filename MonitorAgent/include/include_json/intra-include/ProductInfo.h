#ifndef __PRODUCT_INFO_H__
#define __PRODUCT_INFO_H__

#ifdef __linux__

#define PRODUCT_FIELD(x) \
    "["  x  "]"

#define PRODUCT_CAT(a, b) \
    a  b

#define PRODUCT_INFO(d, v) \
    static char ident[] = "@(#)" \
                           PRODUCT_FIELD(d) \
                           PRODUCT_FIELD(PRODUCT_CAT("V", v)) \
                           PRODUCT_FIELD(__DATE__) \
                           PRODUCT_FIELD(__TIME__)
#else

#define PRODUCT_FIELD(x) \
    "[" ## x ## "]"

#define PRODUCT_CAT(a, b) \
    a ## b

#define PRODUCT_INFO(d, v) \
    static char ident[] = "@(#)" \
                          ## PRODUCT_FIELD(d) \
                          ## PRODUCT_FIELD(PRODUCT_CAT("V", v)) \
                          ## PRODUCT_FIELD(__DATE__) \
                          ## PRODUCT_FIELD(__TIME__)

#endif

#endif

