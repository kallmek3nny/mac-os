/* Instruction-matching decompilation of 26B131-arm64e AGXMetalG18G (Apple Silicon M6)
 * AGX::DebuggerSupport::ConnectionUnix methods (compiled at -O0 in the shipping bundle).
 */

namespace AGX {
namespace DebuggerSupport {

class ConnectionUnix {
public:
    int a;
    int b;
    int clientFd;
    int serverFd;

    bool isConnectedToServer();
    bool isConnectedToClient();
};

bool ConnectionUnix::isConnectedToServer() {
    return serverFd >= 0;
}

bool ConnectionUnix::isConnectedToClient() {
    return clientFd >= 0;
}

} // namespace DebuggerSupport
} // namespace AGX
