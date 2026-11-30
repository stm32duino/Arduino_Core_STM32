## Contributing guide
This document serves as a checklist before contributing to this repository.
It includes links to read up on if topics are unclear to you.

This guide mainly focuses on the proper use of Git.

### 1. Before opening an issue
To report a bug/request please file an issue in the right repository
(example for [Arduino_Core_STM32](https://github.com/stm32duino/Arduino_Core_STM32/issues/new/choose)).
But check the following boxes before posting an issue:

- [ ] `Make sure you are using the latest STM32 core and libraries versions.` See [latest core here](https://github.com/stm32duino/Arduino_Core_STM32/releases/latest).
- [ ] `Your issue is NOT a question/feedback/suggestions.` This should be discussed on the:
  * [stm32duino Github discussions](https://github.com/orgs/stm32duino/discussions)
  * [stm32duino forum](http://stm32duino.com):
   * questions on the [STM32 Core](http://stm32duino.com/viewforum.php?f=35).
   * bugs/enhancements on the [STM core: Bugs and enhancements](http://stm32duino.com/viewforum.php?f=38).
- [ ] `Make sure your issue is not already reported/fixed on GitHub or discussed on the forum` See [stm32duino forum](http://stm32duino.com).
- [ ] `Make sure you are working on the right repository.` See the table below.

| Repositories | Projects |
|---|---|
|[STM32 Core](https://github.com/stm32duino/Arduino_Core_STM32) | Arduino core support for STM32 based boards |
|[STM32 Tools](https://github.com/stm32duino/Arduino_Tools) | Contains several tools (upload, scripts,...) |
|[STM32 Examples](https://github.com/stm32duino/STM32Examples) | Arduino library to provide examples related to STM32 |
|[Board Manager Files](https://github.com/stm32duino/BoardManagerFiles) | Storage for Arduino Boards Manager JSON file |
|[CMSIS module](https://github.com/stm32duino/ArduinoModule-CMSIS) | Mainly storage |
|[SVD Files](https://github.com/stm32duino/stm32_svd) | Mainly storage |
|[STM32 Libraries for Arduino IDE](https://github.com/stm32duino) | Search on the STM32duino GitHub repository |

### 2. Posting the issue
When you have checked the previous boxes. Please consider the following points before posting the issue.

- [ ] `Describe the issue based on the behaviour you were expecting`
- [ ] `Post complete error messages using markdown code fencing:` [Markdown Code Fencing Example](https://guides.github.com/features/mastering-markdown/#examples)
- [ ] `Provide a full set of steps necessary to reproduce the issue`
- [ ] `Demonstration code should be complete, correct and the minimum amount necessary to reproduce the issue`

### 3. Pull Requests
About [Pull Requests](https://help.github.com/articles/about-pull-requests/)

### 4. Commit messages
An easy to read pull request will speed up the merging process. Your commit messages need to be logically separate.
And containing enough information on their own. When this is done consistently your pull request will have an easy
to read log of changes.

Your commits need to be atomic which allows the repository to remain flexible after merging.

Commit messages follow the [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/) format:
```
<type>(<scope>): <summary>
```
The scope is optional.

- **type**: `feat`, `fix`, `perf`, `refactor`, `docs`, `ci`, `build`, `chore`, `style`, `test` or `revert`.
- **scope**: the area touched, for example `core`, `system`, `uart`, `usb`, `i2c`, `spi`, `timer`, `cmake`, `ci`, `docs`,
`variants` (or the STM32 series in lowercase such as `h5`, `c5`, `wl3` for series-wide changes).
Check `git log` to reuse the scopes already in use.
- A breaking change is marked with `!` before the colon (`feat(api)!: ...`) or with a `BREAKING CHANGE:` footer.

If you did not read the following 7 points before or just want to fresh up. Please read up on them on this [website](https://chris.beams.io/posts/git-commit) by Chris Beams.
They apply with the adaptations listed in points 2, 3 and 5.

1. Separate subject from body with a blank line
2. Limit the subject line (first line) to 50 characters if possible, 72 at most (the `type(scope): ` prefix counts)
3. Start the summary after the prefix with a lowercase letter (except for acronyms and identifiers such as `HAL` or `I3C`)
4. Do not end the subject line with a period `(.)`
5. Use the imperative mood in the subject line.
This should be in the written as giving an instruction for example "fix save-as bug" (it shows what the PR achieves when merging it)
6. Wrap body at 72 characters
7. Use the body to explain what, why and how

Every commit must be signed off (`git commit -s`).
This adds a `Signed-off-by: Your Name <your.email@example.com>` trailer.

If an AI assistant helped to write the change, add an `Assisted-by: <tool>: <model>` trailer
(for example `Assisted-by: GitHub Copilot: claude-sonnet-5.5`).
Do not use `Co-authored-by:` for this, it is reserved for human co-authors.
You remain responsible for the change and must review it before submitting.
If your pull request fixes, closes or resolves an issue please reference it in the body with the following [syntax](https://help.github.com/articles/closing-issues-via-commit-messages/). Also see the last lines of the following example.
For an issue of another repository use the full form `owner/repo#123`.

A general example with these guidelines in mind is shown below:
```
fix(uart): use no parity for the debug UART

More detailed explanatory text, if necessary. Wrap it to about 72
characters or so. The blank line separating the summary from the
body is critical (unless you omit the body entirely); various tools
like `log`, `shortlog` and `rebase` can get confused if you run the
two together.

Explain the problem that this commit is solving. Focus on why you
are making this change as opposed to how (the code explains that).
Are there side effects or other unintuitive consequences of this
change? Here's the place to explain them.

Further paragraphs come after blank lines.

 - Bullet points are okay, too

If you use an issue tracker, put references to them at the bottom,
like this:

Fixes: #123
Refs: #456, #789
Assisted-by: GitHub Copilot: claude-sonnet-5.5
Signed-off-by: Your Name <your.email@example.com>
```

### 5. Rebasing pull requests
When different people are working on the Arduino project simultaneously, pull requests can go stale quickly. A "stale" pull request is one that is no longer up to date with the latest merges in the project. It needs to be updated before it can be merged.

Most often pull requests become stale when merge conflicts occur. This happens when two pull requests both modify similar lines in the same file and one gets merged, the unmerged request will now have a merge conflict and needs updating.

When your pull request is stale, you will need to rebase your branch on the current main branch before you can merge it without conflicts.

More information about rebasing can be found at the repository of [edX](https://github.com/edx/edx-platform/wiki/How-to-Rebase-a-Pull-Request).

### 6. Validate the change
Run the checks relevant to the files you changed and include the commands and important results in the pull request description.

- Documentation changes must pass the strict MkDocs build (see the [documentation workflow](docs/development/Documentation-workflow.md) to set up the environment):
  ```console
  "$HOME/.venvs/stm32duino-docs/bin/mkdocs" build --strict
  ```
- Changes under `cores/`, `libraries/` or `variants/` must pass the AStyle check (see [Code style](docs/development/Astyle.md)):
  ```console
  python3 CI/astyle/astyle.py -g
  ```
- For source changes, also run the applicable build, example or test checks for the affected board families.

### 7. Merged!
When your pull request is merged please update the related documentation if the change affects user-facing behavior, supported boards, examples, build options, or upload and debugging workflows.
[Documentation](https://stm32duino.github.io/)

### Development guides
Use the guide that matches the type of change:

- [Using the Git repository](docs/development/Using-git-repository.md): how to work with a local core checkout.
- [Adding a board variant](docs/development/Add-a-new-variant/overview.md): new generic and dedicated board variants.
- [Code style and AStyle](docs/development/Astyle.md): required formatting and local validation commands.
- [Documentation workflow](docs/development/Documentation-workflow.md): how to edit, build, preview, and publish documentation.
- [Source locations](docs/development/Where-are-sources.md): the main core and board-package directories.
