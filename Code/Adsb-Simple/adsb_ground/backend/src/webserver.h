#ifndef ADSBOOST_WEBSERVER_H_
#define ADSBOOST_WEBSERVER_H_

#include <condition_variable>
#include <mutex>

#ifdef FFF
#include "App.h"
#include "contact.h"

void broadcastWhenReady(uWS::SSLApp *globalApp);
void run_webserver(SharedContactList *contacts, int port);
#endif

#endif  // ADSBOOST_WEBSERVER_H_
