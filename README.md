# Desk Buddy

A little round desk pet for two ESP32 boards. He keeps himself up to date from this repository.

| Folder or file | What it is |
|---|---|
| `Desk_Buddy_C3` | Buddy's code (the same code runs on the C3 and the S3) |
| `Web_page_source` | The phone page and eye lab, before they're packed into his code |
| `docs` | The install page, and the finished programs |
| `buddy.json`, `buddy-s3.json` | The notes Buddy reads to see if there's a newer version |
| `tools`, `.github` | The automatic build |
| `GUIDE.md` | How to set him up and use him |

**How an update gets to Buddy:** the code changes and its version number goes up. GitHub builds it for both boards. If both
builds pass their checks, the finished programs and the notes are saved here. Buddy looks every 6 hours and installs it when he's idle.
To get it straight away: Settings > **Updates** > **Check now**.

If a build fails, nothing changes here and Buddy stays on the version he has.

## Licence

All rights reserved: see `LICENSE`. The code is public so Buddy can fetch his updates, but it isn't open source. The libraries he's
built with belong to their authors: see `NOTICES.md`.
