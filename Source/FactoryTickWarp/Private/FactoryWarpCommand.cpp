#include "FactoryWarpCommand.h"
#include "WarpRuntime.h"


AFactoryWarpCommand::AFactoryWarpCommand() {
    CommandName = TEXT("tick");
    bOnlyUsableByPlayer = true;
    Usage = NSLOCTEXT("FactoryTickWarp", "Usage", "/tick warp [minutes|forever] [visible] | /tick status | /tick stop");
}
EExecutionStatus AFactoryWarpCommand::ExecuteCommand_Implementation(UCommandSender* Sender,
    const TArray<FString>& Arguments, const FString&) {
    return FactoryWarp::HandleCommand(Sender, Arguments);
}
