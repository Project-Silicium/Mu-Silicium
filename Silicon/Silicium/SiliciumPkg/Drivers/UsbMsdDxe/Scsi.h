#ifndef _SCSI_H_
#define _SCSI_H_

//
// SCSI Operation Codes.
//
#define SCSI_TEST_UNIT_READY              0x00
#define SCSI_REQUEST_SENSE                0x03
#define SCSI_INQUIRY                      0x12
#define SCSI_MODE_SELECT6                 0x15
#define SCSI_MODE_SENSE6                  0x1A
#define SCSI_START_STOP_UNIT              0x1B
#define SCSI_PREVENT_ALLOW_MEDIUM_REMOVAL 0x1E
#define SCSI_READ_FORMAT_CAPACITIES       0x23
#define SCSI_READ_CAPACITY10              0x25
#define SCSI_READ10                       0x28
#define SCSI_WRITE10                      0x2A
#define SCSI_VERIFY10                     0x2F
#define SCSI_SYNCHRONIZE_CACHE10          0x35
#define SCSI_MODE_SENSE10                 0x5A
#define SCSI_READ16                       0x88
#define SCSI_WRITE16                      0x8A
#define SCSI_READ_CAPACITY16              0x9E
#define SCSI_REPORT_LUNS                  0xA0

//
// SCSI Sense Keys.
//
#define SCSI_SENSE_NO_SENSE               0x00
#define SCSI_SENSE_NOT_READY              0x02
#define SCSI_SENSE_MEDIUM_ERROR           0x03
#define SCSI_SENSE_ILLEGAL_REQUEST        0x05
#define SCSI_SENSE_UNIT_ATTENTION         0x06
#define SCSI_SENSE_DATA_PROTECT           0x07

//
// Additional Sense Codes.
//
#define SCSI_ASC_NO_ADDITIONAL_SENSE      0x00
#define SCSI_ASC_INVALID_COMMAND          0x20
#define SCSI_ASC_LBA_OUT_OF_RANGE         0x21
#define SCSI_ASC_INVALID_FIELD_IN_CDB     0x24
#define SCSI_ASC_WRITE_PROTECTED          0x27
#define SCSI_ASC_MEDIUM_NOT_PRESENT       0x3A

//
// Response Lengths.
//
#define SCSI_INQUIRY_LENGTH               36
#define SCSI_REQUEST_SENSE_LENGTH         18
#define SCSI_READ_CAPACITY10_LENGTH       8
#define SCSI_READ_CAPACITY16_LENGTH       32
#define SCSI_MODE_SENSE6_LENGTH           4
#define SCSI_MODE_SENSE10_LENGTH          8
#define SCSI_READ_FORMAT_CAPACITIES_LENGTH 12
#define SCSI_REPORT_LUNS_LENGTH           16

#endif /* _SCSI_H_ */