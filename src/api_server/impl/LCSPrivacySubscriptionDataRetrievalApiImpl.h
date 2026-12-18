/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */
/*
 * LCSPrivacySubscriptionDataRetrievalApiImpl.h
 *
 * Nudm_SDM — LCS Privacy Subscription Data Retrieval implementation
 */

#ifndef LCS_PRIVACY_SUBSCRIPTION_DATA_RETRIEVAL_API_IMPL_H_
#define LCS_PRIVACY_SUBSCRIPTION_DATA_RETRIEVAL_API_IMPL_H_

#include <LCSPrivacySubscriptionDataRetrievalApi.h>
#include <pistache/endpoint.h>
#include <pistache/http.h>
#include <optional>
#include <pistache/router.h>

#include "LcsPrivacyData.h"
#include "udm_app.hpp"

namespace oai {
namespace udm {
namespace api {

using namespace oai::udm::app;

class LCSPrivacySubscriptionDataRetrievalApiImpl
    : public oai::udm::api::LCSPrivacySubscriptionDataRetrievalApi {
 public:
  LCSPrivacySubscriptionDataRetrievalApiImpl(
      std::shared_ptr<Pistache::Rest::Router>, udm_app* udm_app_inst,
      std::string address);
  ~LCSPrivacySubscriptionDataRetrievalApiImpl() {}

  void get_lcs_privacy_data(
      const std::string& supi,
      const std::optional<std::string>& supportedFeatures,
      const std::optional<Pistache::Http::Header::Raw>& ifNoneMatch,
      const std::optional<Pistache::Http::Header::Raw>& ifModifiedSince,
      Pistache::Http::ResponseWriter& response);

 private:
  udm_app* const m_udm_app;
  std::string m_address;
};

}  // namespace api
}  // namespace udm
}  // namespace oai

#endif
