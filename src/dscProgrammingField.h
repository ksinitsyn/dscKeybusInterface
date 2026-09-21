#ifndef dscProgrammingField_h
#define dscProgrammingField_h

#include <stdint.h>

// Encodes the response observed from an LCD keypad after it submits the value
// currently displayed by panel command 0x6E. Only the captured 2-digit and
// 3-digit decimal field formats are supported.
inline bool dscEncodeProgrammingFieldReply(const uint8_t panelDisplay[4],
                                           uint8_t digitCount,
                                           uint8_t reply[5]) {
  if (digitCount == 2 && (panelDisplay[0] >> 4) <= 9 &&
      (panelDisplay[0] & 0x0F) <= 9 && panelDisplay[1] == 0 &&
      panelDisplay[2] == 0 && panelDisplay[3] == 0) {
    for (uint8_t i = 0; i < 4; i++) reply[i] = panelDisplay[i];
  }
  else if (digitCount == 3 && panelDisplay[1] == 0 &&
           panelDisplay[2] == 0 && panelDisplay[3] == 0) {
    reply[0] = panelDisplay[0];
    reply[1] = (panelDisplay[0] % 10) << 4;
    reply[2] = 0;
    reply[3] = 0;
  }
  else return false;

  reply[4] = reply[0] + reply[1] + reply[2] + reply[3];
  return true;
}

#endif  // dscProgrammingField_h
