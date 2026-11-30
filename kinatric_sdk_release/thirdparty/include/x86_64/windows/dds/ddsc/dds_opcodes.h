 \
\
\
\
\
\
\
\
\
\


#ifndef DDS_OPCODES_H
#define DDS_OPCODES_H

#include "dds/ddsrt/align.h"
#include "dds/ddsrt/static_assert.h"

#if defined (__cplusplus)
extern "C" {
#endif

 \
\
\
\
\
\
\
\
\


 \
\
\
\

#define DDS_OP_MASK               0xff000000

 \
\
\
\

#define DDS_OP_TYPE_FLAGS_MASK    0x00800000

 \
\
\
\

#define DDS_OP_TYPE_MASK          0x007f0000

 \
\
\
\

#define DDS_OP_SUBTYPE_MASK       0x0000ff00

 \
\
\
\

#define DDS_OP_JMP_MASK           0x0000ffff

 \
\
\
\

#define DDS_OP_FLAGS_MASK         0x000000ff

 \
\
\
\

#define DDS_JEQ_TYPE_FLAGS_MASK   0x00800000

 \
\
\
\

#define DDS_JEQ_TYPE_MASK         0x007f0000

 \
\
\
\

#define DDS_PLM_FLAGS_MASK        0x00ff0000

 \
\
\
\

#define DDS_KOF_OFFSET_MASK       0x0000ffff



 \
\
\
\

#define DDS_OP(o)             ((enum dds_stream_opcode) ((o) & DDS_OP_MASK))

 \
\
\
\

#define DDS_OP_TYPE(o)        ((enum dds_stream_typecode) (((o) & DDS_OP_TYPE_MASK) >> 16))

 \
\
\
\
\

#define DDS_OP_TYPE_FLAGS(o)  ((o) & DDS_OP_TYPE_FLAGS_MASK)

 \
\
\
\
\

#define DDS_OP_SUBTYPE(o)     ((enum dds_stream_typecode) (((o) & DDS_OP_SUBTYPE_MASK) >> 8))

 \
\
\
\
\

#define DDS_OP_FLAGS(o)       ((o) & DDS_OP_FLAGS_MASK)

 \
\
\
\
\

#define DDS_OP_ADR_JSR(o)     ((int16_t) ((o) & DDS_OP_JMP_MASK))

 \
\
\
\
\

#define DDS_OP_ADR_PLM(o)     ((int16_t) ((o) & DDS_OP_JMP_MASK))

 \
\
\
\
\

#define DDS_OP_LENGTH(o)      ((uint16_t) ((o) & DDS_OP_JMP_MASK))

 \
\
\
\
\

#define DDS_OP_JUMP(o)        ((int16_t) ((o) & DDS_OP_JMP_MASK))

 \
\
\
\
\

#define DDS_OP_ADR_JMP(o)     ((o) >> 16)

 \
\
\
\
\

#define DDS_JEQ_TYPE(o)       ((enum dds_stream_typecode) (((o) & DDS_JEQ_TYPE_MASK) >> 16))

 \
\
\
\
\

#define DDS_JEQ_TYPE_FLAGS(o) ((o) & DDS_JEQ_TYPE_FLAGS_MASK)

 \
\
\
\
\

#define DDS_PLM_FLAGS(o)      ((enum dds_stream_typecode) (((o) & DDS_PLM_FLAGS_MASK) >> 16))



 \
\
\

enum dds_stream_opcode {
   \

  DDS_OP_RTS = 0x00 << 24,

   \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

  DDS_OP_ADR = 0x01 << 24,

   \
\
\
\
\

  DDS_OP_JSR = 0x02 << 24,

   \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

  DDS_OP_JEQ = 0x03 << 24,

   \
\

  DDS_OP_DLC = 0x04 << 24,

   \
\
\

  DDS_OP_PLC = 0x05 << 24,

   \
\
\
\
\
\
\
\
\

  DDS_OP_PLM = 0x06 << 24,

   \
\
\
\
\
\
\

  DDS_OP_KOF = 0x07 << 24,

   
  DDS_OP_JEQ4 = 0x08 << 24
};

 \
\
\

enum dds_stream_typecode {
  DDS_OP_VAL_1BY = 0x01,  
  DDS_OP_VAL_2BY = 0x02,  
  DDS_OP_VAL_4BY = 0x03,  
  DDS_OP_VAL_8BY = 0x04,  
  DDS_OP_VAL_STR = 0x05,  
  DDS_OP_VAL_BST = 0x06,  
  DDS_OP_VAL_SEQ = 0x07,  
  DDS_OP_VAL_ARR = 0x08,  
  DDS_OP_VAL_UNI = 0x09,  
  DDS_OP_VAL_STU = 0x0a,  
  DDS_OP_VAL_BSQ = 0x0b,  
  DDS_OP_VAL_ENU = 0x0c,  
  DDS_OP_VAL_EXT = 0x0d,  
  DDS_OP_VAL_BLN = 0x0e,  
  DDS_OP_VAL_BMK = 0x0f   
};

 \
\
\
\

enum dds_stream_typecode_primary {
  DDS_OP_TYPE_1BY = DDS_OP_VAL_1BY << 16,  
  DDS_OP_TYPE_2BY = DDS_OP_VAL_2BY << 16,  
  DDS_OP_TYPE_4BY = DDS_OP_VAL_4BY << 16,  
  DDS_OP_TYPE_8BY = DDS_OP_VAL_8BY << 16,  
  DDS_OP_TYPE_STR = DDS_OP_VAL_STR << 16,  
  DDS_OP_TYPE_BST = DDS_OP_VAL_BST << 16,  
  DDS_OP_TYPE_SEQ = DDS_OP_VAL_SEQ << 16,  
  DDS_OP_TYPE_ARR = DDS_OP_VAL_ARR << 16,  
  DDS_OP_TYPE_UNI = DDS_OP_VAL_UNI << 16,  
  DDS_OP_TYPE_STU = DDS_OP_VAL_STU << 16,  
  DDS_OP_TYPE_BSQ = DDS_OP_VAL_BSQ << 16,  
  DDS_OP_TYPE_ENU = DDS_OP_VAL_ENU << 16,  
  DDS_OP_TYPE_EXT = DDS_OP_VAL_EXT << 16,  
  DDS_OP_TYPE_BLN = DDS_OP_VAL_BLN << 16,  
  DDS_OP_TYPE_BMK = DDS_OP_VAL_BMK << 16   
};

 \
\
\
\
\
\
\
\

#define DDS_OP_FLAG_EXT (1u << 23)



 \
\
\
\
\
\

enum dds_stream_typecode_subtype {
  DDS_OP_SUBTYPE_1BY = DDS_OP_VAL_1BY << 8,  
  DDS_OP_SUBTYPE_2BY = DDS_OP_VAL_2BY << 8,  
  DDS_OP_SUBTYPE_4BY = DDS_OP_VAL_4BY << 8,  
  DDS_OP_SUBTYPE_8BY = DDS_OP_VAL_8BY << 8,  
  DDS_OP_SUBTYPE_STR = DDS_OP_VAL_STR << 8,  
  DDS_OP_SUBTYPE_BST = DDS_OP_VAL_BST << 8,  
  DDS_OP_SUBTYPE_SEQ = DDS_OP_VAL_SEQ << 8,  
  DDS_OP_SUBTYPE_ARR = DDS_OP_VAL_ARR << 8,  
  DDS_OP_SUBTYPE_UNI = DDS_OP_VAL_UNI << 8,  
  DDS_OP_SUBTYPE_STU = DDS_OP_VAL_STU << 8,  
  DDS_OP_SUBTYPE_BSQ = DDS_OP_VAL_BSQ << 8,  
  DDS_OP_SUBTYPE_ENU = DDS_OP_VAL_ENU << 8,  
  DDS_OP_SUBTYPE_BLN = DDS_OP_VAL_BLN << 8,  
  DDS_OP_SUBTYPE_BMK = DDS_OP_VAL_BMK << 8   
};

 \
\
\
\
\
\
\

#define DDS_OP_FLAG_KEY  (1u << 0)

 \
\
\
\
\
\
\
\
\
\
\

#define DDS_OP_FLAG_DEF  (1u << 1)

 \
\
\
\
\

#define DDS_OP_FLAG_FP   (1u << 1)

 \
\
\
\
\

#define DDS_OP_FLAG_SGN  (1u << 2)

 \
\
\
\
\

#define DDS_OP_FLAG_MU   (1u << 3)

 \
\
\
\
\
\

#define DDS_OP_FLAG_BASE (1u << 4)

 \
\
\
\
\
\

#define DDS_OP_FLAG_OPT  (1u << 5)

 \
\
\
\

#define DDS_OP_FLAG_SZ_SHIFT  (6)

 \
\
\
\
\
\
\
\

#define DDS_OP_FLAG_SZ_MASK   (3u << DDS_OP_FLAG_SZ_SHIFT)

 \
\
\
\

#define DDS_OP_FLAGS_SZ(f)    (1u << (((f) & DDS_OP_FLAG_SZ_MASK) >> DDS_OP_FLAG_SZ_SHIFT))

 \
\
\
\

#define DDS_OP_TYPE_SZ(o)     DDS_OP_FLAGS_SZ(DDS_OP_FLAGS(o))

 \
\
\
\


 \
\
\
\
\
\
\
\
\
\

#define DDS_TOPIC_NO_OPTIMIZE                   (1u << 0)

 \
\
\
\
\
\
\

#define DDS_TOPIC_FIXED_KEY                     (1u << 1)

 \
\
\
\

#define DDS_TOPIC_CONTAINS_UNION                (1u << 2)


 

 \
\
\
\

#define DDS_TOPIC_FIXED_SIZE                    (1u << 4)

 \
\
\
\
\
\
\
\
\
\

#define DDS_TOPIC_FIXED_KEY_XCDR2               (1u << 5)

 \
\
\
\

#define DDS_TOPIC_XTYPES_METADATA               (1u << 6)

 \
\
\
\

#define DDS_TOPIC_RESTRICT_DATA_REPRESENTATION  (1u << 7)

 \
\
\
\

#define DDS_FIXED_KEY_MAX_SIZE (16)

#if defined(__cplusplus)
}
#endif

#endif  
