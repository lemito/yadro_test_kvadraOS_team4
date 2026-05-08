#include <userver/clients/dns/component.hpp>
#include <userver/clients/http/component_list.hpp>
#include <userver/components/component.hpp>
#include <userver/components/component_list.hpp>
#include <userver/components/minimal_server_component_list.hpp>
#include <userver/congestion_control/component.hpp>
#include <userver/server/handlers/ping.hpp>
#include <userver/server/handlers/tests_control.hpp>
#include <userver/testsuite/testsuite_support.hpp>

#include <userver/utils/daemon_run.hpp>

#include <hello.hpp>

int main(int argc, char* argv[]) {
  auto component_list = components::MinimalServerComponentList()
                            .Append<server::handlers::Ping>()
                            .Append<components::TestsuiteSupport>()
                            .AppendComponentList(clients::http::ComponentList())
                            .Append<clients::dns::Component>()
                            .Append<server::handlers::TestsControl>()
                            .Append<congestion_control::Component>()
                            .Append<task4_os::Hello>();

  return utils::DaemonMain(argc, argv, component_list);
}