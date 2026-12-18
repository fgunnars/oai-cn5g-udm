/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#include "LCSPrivacySubscriptionDataRetrievalApi.h"

#include "Helpers.h"
#include "udm_sbi_helper.hpp"
#include "udm_config.hpp"

extern oai::udm::config::udm_config udm_cfg;

namespace oai {
namespace udm {
namespace api {

using namespace oai::udm::config;
using namespace oai::_3gpp::model::helpers;
using namespace oai::_3gpp::model;

LCSPrivacySubscriptionDataRetrievalApi::
    LCSPrivacySubscriptionDataRetrievalApi(
        std::shared_ptr<Pistache::Rest::Router> rtr) {
  router = rtr;
}

void LCSPrivacySubscriptionDataRetrievalApi::init() {
  setupRoutes();
}

void LCSPrivacySubscriptionDataRetrievalApi::setupRoutes() {
  using namespace Pistache::Rest;

  Routes::Get(
      *router,
      udm_sbi_helper::SubscriberDataManagementServiceBase +
          "/:supi/lcs-privacy-data",
      Routes::bind(
          &LCSPrivacySubscriptionDataRetrievalApi::
              get_lcs_privacy_data_handler,
          this));

  router->addCustomHandler(Routes::bind(
      &LCSPrivacySubscriptionDataRetrievalApi::
          lcs_privacy_subscription_data_retrieval_api_default_handler,
      this));
}

void LCSPrivacySubscriptionDataRetrievalApi::get_lcs_privacy_data_handler(
    const Pistache::Rest::Request& request,
    Pistache::Http::ResponseWriter response) {
  auto supi = request.param(":supi").as<std::string>();

  auto supportedFeaturesQuery = request.query().get("supported-features");
  std::optional<std::string> supportedFeatures;
  if (supportedFeaturesQuery.has_value()) {
    std::string value;
    if (fromStringValue(supportedFeaturesQuery.value(), value)) {
      supportedFeatures = std::make_optional(value);
    }
  }

  auto ifNoneMatch     = request.headers().tryGetRaw("If-None-Match");
  auto ifModifiedSince = request.headers().tryGetRaw("If-Modified-Since");

  try {
    this->get_lcs_privacy_data(
        supi, supportedFeatures, ifNoneMatch, ifModifiedSince, response);
  } catch (nlohmann::detail::exception& e) {
    response.send(Pistache::Http::Code::Bad_Request, e.what());
    return;
  } catch (std::exception& e) {
    response.send(Pistache::Http::Code::Internal_Server_Error, e.what());
    return;
  }
}

void LCSPrivacySubscriptionDataRetrievalApi::
    lcs_privacy_subscription_data_retrieval_api_default_handler(
        const Pistache::Rest::Request&,
        Pistache::Http::ResponseWriter response) {
  response.send(
      Pistache::Http::Code::Not_Found, "The requested method does not exist");
}

}  // namespace api
}  // namespace udm
}  // namespace oai
