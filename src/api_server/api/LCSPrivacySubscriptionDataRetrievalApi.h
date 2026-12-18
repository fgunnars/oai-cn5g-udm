/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */
/*
 * LCSPrivacySubscriptionDataRetrievalApi.h
 *
 * Nudm_SDM — LCS Privacy Subscription Data Retrieval
 */

#ifndef LCSPrivacySubscriptionDataRetrievalApi_H_
#define LCSPrivacySubscriptionDataRetrievalApi_H_

#include <pistache/http.h>
#include <pistache/http_headers.h>
#include <optional>
#include <pistache/router.h>

#include <string>

#include "LcsPrivacyData.h"
#include "ProblemDetails.h"

namespace oai {
namespace udm {
namespace api {

class LCSPrivacySubscriptionDataRetrievalApi {
 public:
  LCSPrivacySubscriptionDataRetrievalApi(
      std::shared_ptr<Pistache::Rest::Router>);
  virtual ~LCSPrivacySubscriptionDataRetrievalApi() {}
  void init();

 private:
  void setupRoutes();

  void get_lcs_privacy_data_handler(
      const Pistache::Rest::Request& request,
      Pistache::Http::ResponseWriter response);
  void lcs_privacy_subscription_data_retrieval_api_default_handler(
      const Pistache::Rest::Request& request,
      Pistache::Http::ResponseWriter response);

  std::shared_ptr<Pistache::Rest::Router> router;

  virtual void get_lcs_privacy_data(
      const std::string& supi,
      const std::optional<std::string>& supportedFeatures,
      const std::optional<Pistache::Http::Header::Raw>& ifNoneMatch,
      const std::optional<Pistache::Http::Header::Raw>& ifModifiedSince,
      Pistache::Http::ResponseWriter& response) = 0;
};

}  // namespace api
}  // namespace udm
}  // namespace oai

#endif /* LCSPrivacySubscriptionDataRetrievalApi_H_ */
