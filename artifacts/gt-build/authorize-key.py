# One-use interactive helper: authorize the local macOS build public key.
# Run elevated only after the human approves Windows UAC. No private key output.
import os, pathlib, subprocess, sys, time
root=pathlib.Path(__file__).resolve().parents[2]
log=root/'artifacts/gt-build/authorize-key.log'
key=pathlib.Path(os.environ['USERPROFILE'])/'.ssh'/'macos-gt-build'
pub=pathlib.Path(str(key)+'.pub').read_text().strip()
command='mkdir -p ~/.ssh; chmod 700 ~/.ssh; echo '+pub+' >> ~/.ssh/authorized_keys; chmod 600 ~/.ssh/authorized_keys; echo GT_BUILD_KEY_ADDED'
with log.open('w',encoding='utf-8') as out:
    print('Authorizing a public SSH key through the Sonoma VM terminal.',file=out,flush=True)
    result=subprocess.run([sys.executable,str(root/'tools/vm-type.py'),'--window','Sonoma','--click','--key','ctrl+g','--text',command,'--enter','--settle','1','--out',str(root/'artifacts/gt-build/authorize-input.json')],cwd=str(root),stdout=out,stderr=out)
    print('Input helper exit:',result.returncode,file=out,flush=True)
    time.sleep(3)
    result=subprocess.run(['ssh','-o','BatchMode=yes','-o','IdentitiesOnly=yes','-o','ConnectTimeout=6','-i',str(key),'-p','2222','kenny@127.0.0.1','uname -s; xcrun --sdk macosx --show-sdk-path'],stdout=out,stderr=out)
    print('SSH_EXIT='+str(result.returncode),file=out,flush=True)
