// ============================================================================
//  netroom.h (2.8) - memory for secure (https) connections.
//  A secure connection needs about 45 KB. The C3 is often just short of that while
//  his screen is running, so this frees some by using a lighter screen for a moment.
//  The S3 has 8 MB spare and never needs it.
// ============================================================================
#pragma once

char netWhy[40] = "";                            // the reason for the last failure, in plain words

static bool netEnough() { return ESP.getFreeHeap() >= 46000 && ESP.getMaxAllocHeap() >= 17500; }

// Call before a secure connection (from netTask). false = still not enough.
bool netRoom(const char* who, bool force = false) {
#if BUDDY_S3
  (void)who; (void)force;
  return true;
#else
  if (!force && netEnough()) return true;
  if (!updating && !canvasSlim) {
    canvasSlimReq = true;                        // the main loop changes the screen over
    for (int i = 0; i < 60 && !canvasSlim; i++) vTaskDelay(pdMS_TO_TICKS(50));
  }
  if (netEnough()) return true;
  Con.printf("%s: not enough memory (free %u, biggest piece %u)\n", who, (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
  strlcpy(netWhy, "low on memory", sizeof(netWhy));
  return false;
#endif
}
void netRoomDone() { canvasSlimReq = false; }    // full colour again

void netExplain(int code) {
  if (code == -1) strlcpy(netWhy, "couldn't connect (-1)", sizeof(netWhy));
  else if (code == -11) strlcpy(netWhy, "no answer in time (-11)", sizeof(netWhy));
  else snprintf(netWhy, sizeof(netWhy), "the site said %d", code);
}
