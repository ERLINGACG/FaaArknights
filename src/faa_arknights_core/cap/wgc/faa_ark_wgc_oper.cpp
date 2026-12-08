//
// Created by HP on 2026/12/4.
//

#include "faa_arknights_core/cap/wgc/faa_ark_wgc.h"
#include "faa_arknights_core/cap/wgc/faa_ark_wgc_names.h"
#include "faa_arknights_core/ms/faa_ark_ms_utils.h"
using faa::arknights::cap::wgc::FaaArknightsWgc;
using faa::core::cap::wgc::FaaWindowCapture;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::ms::utils::sync_send;
void FaaArknightsWgc::addWgcOper(cloud::ms::FaaCloudBaseMs* cloud_ms)
{
    cloud_ms->addOperator(kFaaArkWgcStart,[this,cloud_ms](FaaCloudProtocol& protocol) {

        sync_send(cloud_ms,protocol,[this,cloud_ms,&protocol]() {
                    if (!this->isRunning()) {
                    if (!this->init(cloud_ms->getLogger(),"明日方舟")) {
                        protocol.setBody({{"error","wgc init failed"}});
                        return;
                    }
                }
                protocol.setBody({{"result","running"}});
            }
        );



    });

    cloud_ms->addOperator(kFaaArkWgcStop,[this,cloud_ms](FaaCloudProtocol& protocol) {

        sync_send(cloud_ms,protocol,[this,&protocol]() {
            if (!this->isRunning()){
                protocol.setBody({{"result","wgc is stopped"}});
                return;
            }
            this->state = WgcCapState::WAIT;
            protocol.setBody({{"result","stopped"}});

        });
    });

}