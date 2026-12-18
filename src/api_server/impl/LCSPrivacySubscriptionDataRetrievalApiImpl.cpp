/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#include "LCSPrivacySubscriptionDataRetrievalApiImpl.h"

#include "logger.hpp"
#include "udm_app.hpp"
#include "udm_config.hpp"

extern oai::udm::config::udm_config udm_cfg;

namespace oai {
namespace udm {
namespace api {

using namespace oai::_3gpp::model;
using namespace oai::udm::config;
using namespace oai::udm::app;

LCSPrivacySubscriptionDataRetrievalApiImpl::
    LCSPrivacySubscriptionDataRetrievalApiImpl(
        std::shared_ptr<Pistache::Rest::Router> rtr, udm_app* udm_app_inst,
        std::string address)
    : LCSPrivacySubscriptionDataRetrievalApi(rtr),
      m_udm_app(udm_app_inst),
      m_address(address) {}

void LCSPrivacySubscriptionDataRetrievalApiImpl::get_lcs_privacy_data(
    const std::string& supi,
    const std::optional<std::string>& supportedFeatures,
    const std::optional<Pistache::Http::Header::Raw>& ifNoneMatch,
    const std::optional<Pistache::Http::Header::Raw>& ifModifiedSince,
    Pistache::Http::ResponseWriter& response) {
  nlohmann::json response_data = {};
  Pistache::Http::Code code    = {};
  uint32_t http_code           = 0;

  m_udm_app->handle_lcs_privacy_data_retrieval(
      supi, response_data, http_code);
  code = static_cast<Pistache::Http::Code>(http_code);

  if ((code == Pistache::Http::Code::Created) or
      (code == Pistache::Http::Code::Accepted) or
      (code == Pistache::Http::Code::Ok) or
      (code == Pistache::Http::Code::No_Content)) {
    response.headers().add<Pistache::Http::Header::ContentType>(
        Pistache::Http::Mime::MediaType("application/json"));
  } else {
    response.headers().add<Pistache::Http::Header::ContentType>(
        Pistache::Http::Mime::MediaType("application/problem+json"));
  }

  Logger::udm_sdm().debug("HTTP response code %d.\n", (int) code);
  response.send(code, response_data.dump());
}

}  // namespace api
}  // namespace udm
}  // namespace oai
