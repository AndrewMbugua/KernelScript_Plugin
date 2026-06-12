// The module 'vscode' contains the VS Code extensibility API
// Import the module and reference it with the alias vscode in your code below
import { ClientRequest } from 'http';
import * as path from 'path';
import * as vscode from 'vscode';

import {
	ServerOptions,
	TransportKind,
	LanguageClientOptions,
	LanguageClient,

} from 'vscode-languageclient/node';

let client: LanguageClient;


// This method is called when your extension is activated
// Your extension is activated the very first time the command is executed
export function activate(context: vscode.ExtensionContext) {
/*
const serverExecutable = path.resolve(
	context.extensionPath,
	'..',
	'kernel-script-language-server',
	'kernel_script_lsp'
);
*/

const serverExecutable = path.resolve(
context.asAbsolutePath('bin/kernel_script_lsp')
);

// Location for the kernel script language server
let serverOptions: ServerOptions = {
	command: serverExecutable,
	args: [],
	transport: TransportKind.stdio
};

let clientOptions: LanguageClientOptions = {
	documentSelector: [{
		scheme: 'file',
		language: 'kernelscript'
	}]
};

client = new LanguageClient(
	'kernel Script Language Server',
	'Kernel Script LSP',
	serverOptions,
	clientOptions
);
client.start();


// Use the console to output diagnostic information (console.log) and errors (console.error)
// This line of code will only be executed once when your extension is activated
console.log('Success, your extension "kernel-script-language" is now active!');

// The command has been defined in the package.json file
// Now provide the implementation of the command with registerCommand
// The commandId parameter must match the command field in package.json
const disposable = vscode.commands.registerCommand('kernel-script-language.helloWorld', () => {
// The code you place here will be executed every time your command is executed
// Display a message box to the user
vscode.window.showInformationMessage('Hello World from Kernel Script Language!');
});


context.subscriptions.push(disposable);
}

// This method is called when your extension is deactivated
export function deactivate(): Thenable<void> | undefined {
	if(!client){
		return undefined;
	}
	return client.stop();
}
