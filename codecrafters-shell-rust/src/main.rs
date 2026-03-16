use clap::{CommandFactory, Parser};
use human_panic::setup_panic;
use log::{info, trace, warn};
#[allow(unused_imports)]
use std::io::{self, Write};
use std::{
    fs::{self, File},
    io::{BufRead, BufReader, IsTerminal, stdin},
    os::unix::fs::PermissionsExt,
    path::PathBuf,
};

const BUILT_IN_COMMANDS: [&str; 3] = ["echo", "exit", "type"];

enum Command {
    ExitCommand,
    EchoCommand { display_string: String },
    TypeCommand { command_name: String },
    CommandNotFound,
}

impl Command {
    fn from_input(input: &str) -> Self {
        let input = input.trim();
        if input == "exit" {
            return Self::ExitCommand;
        };
        if let Some(pos) = input.find("echo ") {
            if pos == 0 {
                return Self::EchoCommand {
                    display_string: input["echo ".len()..].to_string(),
                };
            }
        }
        if let Some(pos) = input.find("type ") {
            if pos == 0 {
                return Self::TypeCommand {
                    command_name: input["type ".len()..].to_string(),
                };
            }
        }
        Self::CommandNotFound
    }
}

enum Action {
    Terminate,
    NoOp,
    Print(String),
}

#[derive(Parser)]
#[command(arg_required_else_help = true)]
struct Cli {
    pattern: String,
    path: std::path::PathBuf,
}

fn main() {
    setup_panic!();
    // let pattern = std::env::args().nth(1).expect("no pattern given");
    // let path = std::env::args().nth(2).expect("no path given");

    // println!("pattern: {:?}, path: {:?}", pattern, path);
    // let args = Cli {
    //     pattern,
    //     path: std::path::PathBuf::from(path),
    // };

    // let args = Cli::parse();

    // let content = std::fs::read_to_string(&args.path).expect("could not read file");
    // for line in content.lines() {
    //     if line.contains(&args.pattern) {
    //         println!("{} ", line);
    //     }
    // }

    while true {
        print!("$ ");
        io::stdout().flush().unwrap();

        let mut input = String::new();
        io::stdin().read_line(&mut input).unwrap();

        let command = Command::from_input(&input);

        let PATH = "/dir1:/dir2:/dir3";
        let paths: Vec<&str> = PATH.split(":").collect();

        // PATH="/usr/bin:/usr/local/bin:$PATH" ./your_program.sh

        match command {
            Command::ExitCommand => break,
            Command::EchoCommand { display_string } => println!("{}", display_string),
            Command::TypeCommand { command_name } => {
                if BUILT_IN_COMMANDS.contains(&command_name.as_str()) {
                    println!("{} is a shell builtin", command_name);
                } else if paths.len() > 0 {
                    println!("go through every dir");
                    for path in paths {
                        println!("{}", path);

                        println!("check if file with command name exist");

                        match fs::metadata(path) {
                            Ok(metadata) => {
                                if metadata.is_file() {
                                    println!("'{}' exists and is a file.", path);
                                    println!("check if the command has executable permission");
                                    let permissions = metadata.permissions();

                                    if permissions.mode() & 0o111 != 0 {
                                        println!("<{}> is <{}>", command_name, path);
                                    } else {
                                        println!("skip and continue to next dir");
                                        break;
                                    }
                                } else {
                                    println!("'{}' exists but is not a file.", path);
                                }
                            }
                            Err(err) => {
                                println!("Could not access '{}': {}", path, err);
                            }
                        }
                    }
                } else {
                    println!("{}: not found", command_name);
                }
            }
            Command::CommandNotFound => println!("{}: command not found", input.trim()),
        }

        // let command = input.trim();
        // match eval_command(command) {
        //     Action::Terminate => break,
        //     Action::NoOp => println!(""),
        //     Action::Print(str) => println!("{str}"),
        // }
    }
    return;
}

fn eval_command(input: &str) -> Action {
    let mut cmd = input.split(" ");

    let binary = if let Some(binary) = cmd.next() {
        binary
    } else {
        return Action::NoOp;
    };

    match binary {
        "exit" => Action::Terminate,
        "echo" => Action::Print(cmd.collect::<Vec<&str>>().join(" ")),
        _ => Action::Print(format!("{binary}: command not found")),
    }
}

// pub fn shave_the_yak(yak: &mut Yak) {
//     trace!("Commencing yak shaving");

//     loop {
//         match find_a_razor() {
//             Ok(razor) => {
//                 info!("Razor located: {razor}");
//                 yak.shave(razor);
//                 break;
//             }
//             Err(err) => {
//                 warn!("Unable to locate a razor: {err}, retrying");
//             }
//         }
//     }
// }
