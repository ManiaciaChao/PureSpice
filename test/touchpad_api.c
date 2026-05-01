#include <assert.h>
#include <string.h>

#include <purespice.h>

#include "../src/ps.h"

static void set_touchpad_supported(bool supported)
{
  PSChannel * channel = &g_ps.channels[PS_CHANNEL_INPUTS];
  channel->connected = true;
  channel->ready = true;
  g_ps.touchpad.rawSupported = supported;
}

int main(void)
{
  assert(!purespice_touchpadRawSupported());
  assert(!purespice_touchpadFrame(NULL));

  set_touchpad_supported(false);
  assert(!purespice_touchpadRawSupported());

  PSTouchpadContact contacts[PS_TOUCHPAD_MAX_CONTACTS + 1];
  memset(contacts, 0, sizeof(contacts));

  PSTouchpadFrame frame =
  {
    .time_usec = 1,
    .contact_count = PS_TOUCHPAD_MAX_CONTACTS + 1,
    .contacts = contacts,
  };

  set_touchpad_supported(true);
  assert(purespice_touchpadRawSupported());
  assert(!purespice_touchpadFrame(&frame));

  frame.contact_count = 1;
  frame.contacts = NULL;
  assert(!purespice_touchpadFrame(&frame));

  contacts[0].contact_id = PS_TOUCHPAD_MAX_CONTACTS;
  frame.contacts = contacts;
  assert(!purespice_touchpadFrame(&frame));

  return 0;
}
